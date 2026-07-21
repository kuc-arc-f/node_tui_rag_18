import React, { useState } from 'react';
import { render, Box, Text } from 'ink';
import TextInput from 'ink-text-input';
import koffi from "koffi";
import { z } from 'zod';
import 'dotenv/config'
import {pg_search} from "./src-ts/pgvector"

const OPENROUTER_API_KEY=process.env.OPENROUTER_API_KEY;
const MODEL_NAME = process.env.OPENROUTER_MODEL;
const GEMINI_API_KEY = process.env.OPENROUTER_MODEL;

const start_str = `Welcome
Chat app Example

`;

const ITEM_DATA = [
  {id: "-1" , type: "info", title: start_str},
];

const agentFunc = async (query: string) => {
  try{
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
    //console.log("query=", q3);
    const res5 = chat_post(q3)
    //console.log("AI=", res5);
    return res5;
  }catch(e){ console.log(e) }
}

function SearchCommandLine() {
  const [query, setQuery] = useState('');
  const [submittedQuery, setSubmittedQuery] = useState('');
  const [items, setItems] = useState(ITEM_DATA);

  const handleSubmit = async (value) => {
    setSubmittedQuery(value);
    setQuery("")
    try{
      let targetStr = value;
      let responseText = "";

      setTimeout(async() => {
        const resp = await agentFunc(targetStr);
        responseText = resp;

        const target = items;
        let uuid = crypto.randomUUID();
        target.push({id: uuid , type: "user" , title: targetStr})
        uuid = crypto.randomUUID();
        target.push({id: uuid , type: "ai" , title: responseText})

        setItems(target)
        setSubmittedQuery("");
      }, 1000);		
    }catch(e){
      console.log(e)
    }
  };


  return (
  <Box flexDirection="column" padding={1}>
    <Box flexDirection="row">
      <Box width="80%" flexDirection="column" padding={0}>
        {items.map(item => {
          if(item.type === "user"){
            return(
              <Box key={item.id} flexDirection="column" marginTop={1} 
              backgroundColor="#2C7CFF" paddingY={1} paddingX={2}>
                <Text bold color="white">{item.title}</Text>
              </Box>
            )
          }      
          if(item.type === "ai"){
            return(
              <Box key={item.id} flexDirection="column" borderStyle="round" marginBottom={0} padding={1}>
                <Text bold color="cyan">AI:</Text>
                <Text>{item.title}</Text>
              </Box>
            )
          }      
          if(item.type === "info"){
            return(
              <Box key={item.id} height={10} flexDirection="column" borderStyle="round" padding={1}>
                <Text bold color="cyan">{item.title}</Text>
                <Text>End: Ctrl + c</Text>
              </Box>
            )
          }      
        })}
      </Box>
      <Box width="20%" flexDirection="column" padding={1}>
        <Text bold >AppName:</Text>
        <Text bold marginTop={1}>version: 0.9.1</Text>
      </Box>    
    </Box>  
    {submittedQuery ? (
    <Box marginTop={1} marginBottom={1} marginLeft={1}>
      <Text color="green" marginTop={1}>Please Wait...</Text>
    </Box>
    ):(<Box />)}
    <Box flexDirection="column" borderStyle="round" padding={1}>
      <Box marginRight={1}>
        <Text bold color="cyan">Input: </Text>
        <TextInput 
          value={query} 
          onChange={setQuery} 
          onSubmit={handleSubmit} 
        />
      </Box>
      <Box marginTop={0} flexDirection="column">
        <Text dimColor>Type your text and press Enter:</Text>
      </Box>
    </Box>

  </Box>
  );  
}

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
  render(<SearchCommandLine />);
}
main();
