import koffi from "koffi";
import 'dotenv/config'

const OPENROUTER_API_KEY=process.env.OPENROUTER_API_KEY;
const MODEL_NAME = process.env.OPENROUTER_MODEL;
const GEMINI_API_KEY = process.env.OPENROUTER_MODEL;

const main = async function(){
  if(!OPENROUTER_API_KEY){
    console.log("OPENROUTER_API_KEY is not set.");
    return;
  }
  if(!MODEL_NAME){
    console.log("OPENROUTER_MODEL is not set.");
    return;
  }
  if(!GEMINI_API_KEY){
    console.log("GEMINI_API_KEY is not set.");
    return;
  }
  const lib = koffi.load('./sample.dll');
  const rag_search = lib.func('char* rag_search(const char* input)');
  const resp = rag_search("二十四節季、検索して");
  console.log("resp=", resp);
}
main();
