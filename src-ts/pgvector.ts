import { Client } from "pg";
import pgvector from "pgvector/pg";



export async function pg_search(embedding){
  try{
    const client = new Client({
        host: "localhost",
        port: 5432,
        user: "root",
        password: "admin",
        database: "mydb",
    });
    await client.connect();

    // vector型の登録
    await pgvector.registerTypes(client);

    /*
    const embedding = [
        0.12,
        0.55,
        0.33,
    ];
    */
    const sql = `
    SELECT
        id,
        content,
        embedding <=> $1 AS distance
    FROM documents
    ORDER BY embedding <=> $1
    LIMIT 1
    `;
    const result = await client.query(sql, [
        pgvector.toSql(embedding)
    ]);
    await client.end();
    return result.rows;
//    console.log(result.rows);
  }catch(e){ console.log(e) }

} 

