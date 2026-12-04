import os
from typing import Literal
from fastapi import FastAPI, HTTPException
from pydantic import BaseModel
from dotenv import load_dotenv
from google import genai
from retriever import Retriever

load_dotenv()


api_key = os.getenv("GEMINI_API_KEY")

client = genai.Client(api_key=api_key)
model_name = "gemini-3.1-flash-lite"


app = FastAPI(title="Campus Help API")

retriever = Retriever()

class AskRequest(BaseModel):
    query : str 
    search_mode : Literal["keyword", "semantic", "hybrid", "none"] = "hybrid"

@app.get("/")
def home():
    return {"Message": "Welcome to campus help ai"}

@app.post("/ask")
def ask_question(request : AskRequest):
    query = request.query
    mode = request.search_mode
    if not query:
        raise HTTPException(status_code=400, detail= "Query cannot be empty")

    sources = []
    if mode == "keyword":
        sources = retriever.keyword_search(query)

    elif mode == "semantic":
        sources = retriever.semantic_search(query)
    elif mode == "hybrid":
        sources = retriever.hybrid_search(query)

    context = ""

    if sources:
        context = "\n\n".join(
            f"Chunk ID: {chunk["id"]} \n Text: {chunk["text"]}"
            for chunk in sources
        )

    if mode == "none":
        prompt = f"""
You are camous help ai assistant
Answer following question concisely and accurately.

STUDENT QUESTION:
{query}
"""
    else:
        prompt = f"""
You Are a CampusHelpAI an assistant that answers questions from ONLY provided context
Rule You should follow:
1. Answer using ONLY the provided context.
2. Cite the Chunk ID(s) supporting your answer.
3. If the answer is not available in the context, reply exactly:
"I could not find this information in the campus handbook."

CONTEXT:
{context if context else "No relevant context was retrieved."}

STUDENT QUESTION:
{query}
"""

    try:
        response = client.models.generate_content(
            model= model_name,
            contents = prompt
        )

        answer = response.text or "The Model Returned an empty response."
    except Exception as e:
        raise HTTPException(
            status_code=502,
            detail=f"Gemini Api error {str(e)}"
        )

    return {
        "query":query,
        "search mode": mode,
        "answer": answer,
        "sources":sources
    }


