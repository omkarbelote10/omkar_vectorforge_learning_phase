import streamlit as st
import requests

API_URL = "http://127.0.0.1:8000/ask"

st.set_page_config(
    page_title= "Campus Help AI",
    page_icon= "🎓",
    layout="wide"
)

st.title("🎓 Campus Help AI")
st.caption(
    "Your AI assistant for college academic and hostel rules. "
    "Ask questions and get answers grounded in the official handbook."
)

st.divider()

mode_options = {
    "No RAG (Pure LLM response)": "none",
    "Keyword Search": "keyword",
    "Semantic Search": "semantic",
    "Hybrid Search": "hybrid"
}

selected_mode = st.radio(
    "Select Search Mode",
    options=list(mode_options.keys()),
    horizontal= True
)

search_mode = mode_options[selected_mode]

query = st.text_area(
    "Enter Your Question",
    placeholder= "e.g. What is the hostel curfue time ?",
    height=100
)

if st.button("Ask CampusHelpAI", type="primary"):
    if not query.strip():
        st.warning("Please Enter a Question. ")

    else:
        payload = {
            "query": query,
            "search_mode":search_mode
        }

        try:
            with st.spinner("Getting Your Answer"):
                response = requests.post(
                    API_URL,
                    json= payload,
                    timeout=120
                )

            response.raise_for_status()
            result = response.json()

            st.subheader("Answer")
            st.markdown(result["answer"])

            sources = result.get("sources", [])

            with st.expander("View retrieved Sources"):
                if sources:
                    for i , source in enumerate(sources, start=1):
                        st.markdown(
                            f"Source {i} - {source["id"]}"
                        )
                        st.write(source["text"])
                        st.divider()

                else:
                    st.info("No retrieved Sources")

        except requests.exceptions.HTTPError:
            st.error("Backend returned an error.")

            try:
                st.code(response.json().get("detail", response.text))
            except Exception:
                st.code(response.text)

        except requests.exceptions.RequestException as e:
            st.error(f"Backend Connection Failed: {str(e)}")

        except Exception as e:
            st.error(f"Something Went wrong: {str(e)}")