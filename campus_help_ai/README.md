# CampusHelp AI

A Retrieval-Augmented Generation (RAG) application that answers student questions using the college academic and hostel handbook.

CampusHelp AI combines keyword retrieval, semantic retrieval, and hybrid retrieval to provide context-grounded answers. The backend uses FastAPI and Google Gemini, while the frontend is built with Streamlit.

## Features

- Loads and splits the handbook PDF into smaller chunks.
- Generates embeddings using `sentence-transformers/all-MiniLM-L6-v2`.
- Stores embeddings in ChromaDB for semantic search.
- Uses BM25 for keyword-based retrieval.
- Combines keyword and semantic rankings using Reciprocal Rank Fusion (RRF).
- Exposes a FastAPI `/ask` endpoint.
- Uses Gemini to generate answers from retrieved context.
- Provides a Streamlit interface with four modes: No RAG, Keyword, Semantic, and Hybrid.
- Displays retrieved source chunks alongside generated answers.

## Architecture

```text
Student question
      |
      v
Streamlit frontend
      |
      v
FastAPI backend (/ask)
      |
      +---- No RAG ----------------------+
      |                                  |
      +---- Keyword search (BM25)        |
      |                                  |
      +---- Semantic search (ChromaDB)   |
      |                                  |
      +---- Hybrid search (RRF)          |
                                         |
                                         v
                              Retrieved context
                                         |
                                         v
                                  Gemini API
                                         |
                                         v
                              Answer + source chunks
```

## Retrieval comparison

The following table summarizes the observations from the four Stage 2 test queries.

| Query | Keyword (K) | Semantic (S) | Hybrid (H) | Best method |
|---|---|---|---|---|
| Q1 – Exact match | Good | Okay | Good | Hybrid |
| Q2 – Conceptual | Bad | Okay | Bad | Semantic |
| Q3 – Mixed | Good | Good | Good | Hybrid |
| Q4 – Factual | Good | Good | Good | Hybrid |

### Detailed observations

| Query | What happened | Reason |
|---|---|---|
| Q1 | Hybrid performed best | Both keyword and semantic search retrieved relevant chunks. Hybrid ranked a commonly retrieved chunk higher. |
| Q2 | Semantic performed best | Keyword search failed. Semantic search found relevant information, but ranked it lower. Since the two methods had no common relevant chunks, hybrid could not prioritize the relevant result effectively within the Top-3. |
| Q3 | All three performed well | Both individual methods retrieved relevant chunks, and hybrid prioritized chunks appearing in both rankings. |
| Q4 | All three performed well | Both methods found relevant information, and hybrid prioritized commonly retrieved chunks. |

**Key observation:** Hybrid retrieval did not outperform the individual methods in every test. Its effectiveness depended on the relevance and overlap of the keyword and semantic rankings.


## Screenshots


### No RAG vs Hybrid RAG

![No RAG vs Hybrid comparison](screenshots/Screenshot_1.jpg)

### Retrieved source chunks

![Retrieved source chunks](screenshots/screenshot_2.jpg)


## Tech stack

- Python
- LangChain document loaders and text splitters
- Sentence Transformers (`all-MiniLM-L6-v2`)
- ChromaDB
- BM25 (`rank-bm25`)
- FastAPI
- Google Gemini API (`google-genai`)
- Streamlit


## Project walkthrough video

[Watch the CampusHelp AI walkthrough](https://drive.google.com/drive/folders/1CGg6KfRDbypPwpp9aXGNhyZwbex2XxYE?usp=drive_link)


