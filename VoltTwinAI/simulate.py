"""Synthetic demo only; use a separate database from real measurements."""
import os,random,time,json,urllib.request
random.seed(42)
key=os.environ['VOLT_KEY']
for i in range(60):
    d=dict(voltage=4.05-i*.003,current=.12+random.uniform(-.02,.02),temperature=27+random.random())
    if i==50:d['temperature']=49
    req=urllib.request.Request('http://127.0.0.1:5000/api/readings',data=json.dumps(d).encode(),headers={'Content-Type':'application/json','X-API-Key':key})
    with urllib.request.urlopen(req) as r: print(i,r.status)
    time.sleep(.25)
