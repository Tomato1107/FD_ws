import asyncio,json,os,sys
from datetime import timedelta
from pathlib import Path
from mcp import ClientSession,StdioServerParameters
from mcp.client.stdio import stdio_client
ROOT=Path('D:/workspace/ida-rea-toolchain')
OUT=Path(__file__).parent
async def main():
 p=StdioServerParameters(command=str(ROOT/'runtime/node-v24.22.2-win-x64/node.exe'),args=[str(ROOT/'node_modules/rea-agents/scripts/rea.mjs'),'mcp'],env={**os.environ,'REA_ANALYSIS_PROVIDER':'ida','REA_IDA_MCP_CONFIG':str(ROOT/'ida-headless.json'),'REA_MCP_OUTPUT_SCHEMA_PROFILE':'off'})
 with (OUT/'rea-stderr.log').open('w',encoding='utf-8') as err:
  async with stdio_client(p,errlog=err) as (read,write):
   async with ClientSession(read,write,read_timeout_seconds=timedelta(seconds=420)) as s:
    init=await s.initialize()
    assert init.serverInfo.version=='6.9.0',init.serverInfo
    cat=await s.list_tools()
    (OUT/'rea-6.9.0-tools.json').write_text(cat.model_dump_json(indent=2),encoding='utf-8')
    print(json.dumps({'ready':True,'version':init.serverInfo.version,'tools':len(cat.tools)}),flush=True)
    while True:
     line=await asyncio.to_thread(sys.stdin.readline)
     if not line: break
     q=json.loads(line)
     if q.get('exit'): break
     try:
      r=await s.call_tool(q['name'],q.get('args',{}))
      d=r.structuredContent
      if d is None: d=json.loads(next(c.text for c in r.content if c.type=='text'))
      (OUT/(q['label']+'.json')).write_text(r.model_dump_json(indent=2),encoding='utf-8')
      print(json.dumps({'id':q['id'],'error':r.isError,'data':d},ensure_ascii=True),flush=True)
     except Exception as e: print(json.dumps({'id':q['id'],'error':True,'message':str(e)}),flush=True)
asyncio.run(main())
