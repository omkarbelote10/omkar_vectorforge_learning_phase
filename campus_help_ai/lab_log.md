
# CampusHelp AI – Lab Log

## 1. No RAG vs RAG

Question: How many minimum teaching days a semester should have ?

No RAG response:
In most higher education systems, a semester is generally required to have a minimum of 90 teaching days (or approximately 15 to 16 weeks of instruction) to meet standard academic credit requirements.
Note: Please check your specific university’s academic handbook or registrar’s office, as requirements can vary by institution and country.

Hybrid RAG response:
A semester must have at least 70 teaching days. (Chunk ID: chunk_8)

Observation:

The No RAG model relied on its pretrained knowledge and provided a general answer based on common higher-education practices (90 teaching days).

Hybrid RAG retrieved the relevant handbook chunk and provided the NITK specific answer of 70 teaching days.

So general LLM response is not necessarily a hallucination, but it may be inaccurate or irrelevant to a particular institution. RAG helps ground the response to domain-specific information, improving factual relevance and reducing unsupported generalizations.

## 2. Keyword vs Semantic vs Hybrid

- Where Keyword performed better:
  When a question contains a unique keyword, such as a course code (CS100), keyword search performs better because it retrieves chunks containing that exact keyword and prioritizes them, especially when the keyword is rare. We observed this in Q1.

- Where Semantic performed better:
  When questions ask about a particular concept without using its exact keywords, semantic search performs better because it retrieves chunks based on meaning rather than relying strictly on keyword matches. (We observed in Q2)

- How Hybrid performed:
  Hybrid search performed better when both keyword and semantic search retrieved relevant chunks. In such cases, chunks common to both search results received higher rankings. (We observed in Q3 and Q4)
  

## 3. Unanswerable Question

Question: What is the monthly electricity bill of the NITK director's residence?

Hybrid response:
I could not find this information in the campus handbook.

Did it refuse safely?
Yes, it refused safely without hallucinating or providing an unsupported answer. This is because, while designing the grounded prompt, we explicitly instructed the model to answer only using the provided context and to state when the required information could not be found.

## 4. Takeaways from Gao et al. (Section II)

1. Indexing:
   RAG converts documents into smaller chunks, generates vector embeddings and stores them in a vector database, making information easier to retrieve. In CampusHelp AI, We implemented this using RecursiveCharacterTextSplitter, Sentence Transformers and ChromaDB.

2. Retrieval:
   When a user asks a question, RAG retrieves the Top-K document chunks most relevant to it using similarity matching. We implemented BM25 keyword search, semantic search and Hybrid Search using Reciprocal Rank Fusion (RRF) to compare retrieval quality.

3. Generation:
   RAG combines the original question with retrieved document chunks and passes them to an LLM to generate a context-aware answer. We implemented this using Gemini with a grounded prompt to ensure answers are based on the NITK handbook rather than general pretrained knowledge.
