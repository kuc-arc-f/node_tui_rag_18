import koffi from "koffi";
import 'dotenv/config'
import {pg_search} from "./pgvector"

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
  try{
    //const query = "二十四節季、検索して"
    const query = "鎌倉時代"
    const lib = koffi.load('./sample.dll');
    const get_embed = lib.func('const char* get_embed(const char* input)');
    const chat_post = lib.func('const char* chat_post(const char* input)');
    const r3 = get_embed(query);
    const j3 = JSON.parse(r3)
    const r4 = await pg_search(j3)
    let q2 = "";
    if(r4[0]) {
      if(r4[0].distance < 0.4){
        q2 = r4[0].content
      }
    }
    //console.log("q2=", q2);
    let q3 = `日本語で、回答して欲しい。
要約して欲しい。

`;
    if(q2){
      q3 += "context:\n"
      q3 += q2
      q3 += "\n user query: "
      q3 += query
    }else{
      q3 += "user query: "
      q3 += query
      q3 += " \n"
    }
    console.log("query=", q3);
    const res5 = chat_post(q3)
    console.log("AI=", res5);
  }catch(e){
    console.log(e)
  }
}
main();
