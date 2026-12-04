from langchain_core.documents import Document
from langchain_community.document_loaders import DirectoryLoader
from langchain_community.document_loaders import PyPDFLoader
from langchain_text_splitters import RecursiveCharacterTextSplitter
import numpy as np
from sentence_transformers import SentenceTransformer
import chromadb
from chromadb.config import Settings
import uuid
from typing import List, Dict, Any, Tuple
from sklearn.metrics.pairwise import cosine_similarity
import os
from rank_bm25 import BM25Okapi
import re




class EmbedingManager:
    def __init__(self, model_name: str = "all-MiniLM-L6-v2"):
        self.model_name = model_name
        self.model = None
        self._load_model()

    def _load_model(self):
        self.model = SentenceTransformer(self.model_name)
        print(f"Embedding dimensions: {self.model.get_sentence_embedding_dimension()}")

    def generate(self, texts: List[str]) -> np.ndarray:
        embeddings = self.model.encode(texts, show_progress_bar = False)
        return embeddings



class ChromadbManager:
        def __init__(self, collection_name: str = "campus_help_ai_collection", persist_dir: str = "data/chromadb_store_v2"):
            self.collection_name = collection_name
            self.persist_dir = persist_dir
            self.client = None
            self.collection = None
            self._initiate_store()

        def _initiate_store(self):
            os.makedirs(self.persist_dir, exist_ok = True)
            self.client = chromadb.PersistentClient(path = self.persist_dir)
            self.collection = self.client.get_or_create_collection(
                name = self.collection_name,
                metadata = {"Description": "Campus rulebook embeddings for RAG"}
            )

        def add_chunks(self, chunks, embedding_manager):
            chunk_texts = [chunk.page_content for chunk in chunks]
            embeddings = embedding_manager.generate(chunk_texts)

            # Prepare data for chromadb
            ids = []
            metadatas = []
            embeddings_list = []

            for i, (chunk, embedding) in enumerate(zip(chunks, embeddings)):
                doc_id = f"chunk_{i}"
                ids.append(doc_id)

                metadatas.append(dict(chunk.metadata))
                embeddings_list.append(embedding.tolist())


            self.collection.upsert(
                ids = ids,
                embeddings= embeddings,
                metadatas = metadatas,
                documents = chunk_texts

            )
            print(f"Total Chunks added in VecorStore: {len(ids)}")

        def search(self, query, k, embedding_manager):
        
            if k <= 0:
                return []

            # 1. Generate query embedding
            query_embedding = embedding_manager.generate([query])[0]

            # 2. Search ChromaDB
            results = self.collection.query(
                query_embeddings=[query_embedding.tolist()],
                n_results=min(k, self.collection.count()),
                include=["documents", "metadatas", "distances"]
            )

            # 3. Format results
            search_results = []

            for i in range(len(results["ids"][0])):
                search_results.append({
                    "id": results["ids"][0][i],
                    "text": results["documents"][0][i],
                    "metadata": results["metadatas"][0][i],
                    "distance": results["distances"][0][i]
                })

            return search_results


class BM25_index():
    def __init__(self):
        self.chunks = None
        self.tokenized_chunks = None
        self.bm25 = None


    def _tokenize_chunks(self, chunks):
        self.chunks = chunks
        self.tokenized_chunks = [re.findall(r"\b\w+\b", chunk.page_content.lower()) for chunk in chunks]

    def add_chunks(self, chunks):
        self._tokenize_chunks(chunks)
        self.bm25 = BM25Okapi(self.tokenized_chunks)
        print(f"Total chunks added in bm25: {len(self.tokenized_chunks)}")
    
    def search(self, query, k):
        if k <= 0 or self.bm25 is None:
            return []
        tokenized_query = re.findall(r"\b\w+\b", query.lower())
        scores = self.bm25.get_scores(tokenized_query)
        ranked_indices = sorted(
            range(len(scores)),
            key = lambda i : scores[i],
            reverse = True
        )

        results = []
        for idx in ranked_indices[:k]:
            results.append({
                "id": f"chunk_{idx}",
                "score": float(scores[idx]),
                "text" : self.chunks[idx].page_content
            })

        return results


class Retriever():
    def __init__(self):
        self.docs = None
        self.chunks = None
        self.texts = None
        self._load_and_split()

        self.embedding_manager = EmbedingManager()

        self.chromadb_store = ChromadbManager()
        self.chromadb_store.add_chunks(self.chunks, self.embedding_manager)
        self.bm25 = BM25_index()
        self.bm25.add_chunks(self.chunks)

    def _load_and_split(self):
        # Load the campus notebook pdf
        dir_loader = DirectoryLoader(
            "data",
            glob = "**/*.pdf",
            loader_cls = PyPDFLoader,
        )
        self.docs = dir_loader.load()
        # split document into chunks
        text_splitter = RecursiveCharacterTextSplitter(
            chunk_size = 500,
            chunk_overlap = 50
        )
        self.chunks = text_splitter.split_documents(self.docs)
        self.texts = [chunk.page_content for chunk in self.chunks]
        print(f"Total Chunks Created: {len(self.chunks)}")

    def keyword_search(self, query, k):
        return self.bm25.search(query, k)

    def semantic_search(self, query, k):
        return self.chromadb_store.search(query, k, self.embedding_manager)


    def hybrid_search(self, query, k):
        keyword_results = self.keyword_search(query, k)
        semantic_results = self.semantic_search(query, k)

        rrf_scores = {}
        chunk_texts = {}

        # add rrf scores for keyword search
        for rank, result in enumerate(keyword_results, start = 1):
            chunk_id = result['id']
            rrf_scores[chunk_id] = rrf_scores.get(chunk_id, 0) + 1 / (60 + rank)
            chunk_texts[chunk_id] = result["text"]

        # add rrf scores for semantic search
        for rank, result in enumerate(semantic_results, start = 1):
            chunk_id = result["id"]
            rrf_scores[chunk_id] = rrf_scores.get(chunk_id, 0) + 1 / (60 + rank)
            chunk_texts[chunk_id] = result["text"]

        ranked_chunks = sorted(
            rrf_scores.items(),
            key = lambda item : item[1],
            reverse = True
        )

        return [
            {
                "id" : chunk_id,
                "rrf_score": score,
                "text": chunk_texts[chunk_id]
            }
            for chunk_id, score in ranked_chunks[:k]
        ]




retriever = Retriever()



questions = {
    "Q1 - Exact Match": "What is course code CS100 ?",
    "Q2 - Conceptual": "Which language is used for instuction in academic course ?",
    "Q3 - Mixed": "If a student has attendance below the required minimum and receives an FA grade, what steps must they take to complete the course, and how does this affect their academic record?",
    "Q4 - Standard Factual": "How many minimum teaching days a semester should have ?"
}

for question_type, query in questions.items():

    print("\n" + "=" * 80)
    print(question_type)
    print("QUERY:", query)

    methods = {
        "KEYWORD": retriever.keyword_search(query, 3),
        "SEMANTIC": retriever.semantic_search(query, 3),
        "HYBRID": retriever.hybrid_search(query, 3)
    }

    for method, results in methods.items():

        print(f"\n---------- {method} SEARCH ----------")

        for rank, result in enumerate(results, start=1):
            score = result.get(
                "score",
                result.get("distance", result.get("rrf_score", 0))
            )

            print(f"\nRank: {rank} | ID: {result['id']} | Score: {score:.5f}")
            print(result["text"])
