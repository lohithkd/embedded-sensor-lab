import os, sqlite3, hmac, time
from flask import Flask, request, jsonify, render_template
from battery import validate, assess
app=Flask(__name__)
app.config['MAX_CONTENT_LENGTH']=4096
DB=os.environ.get('VOLT_DB','telemetry.db')
KEY=os.environ.get('VOLT_KEY','')
def db():
    c=sqlite3.connect(DB)
    c.row_factory=sqlite3.Row
    c.execute('CREATE TABLE IF NOT EXISTS readings(id INTEGER PRIMARY KEY, ts REAL, voltage REAL,current REAL,temperature REAL, baseline INTEGER DEFAULT 0)')
    return c
@app.get('/')
def index(): return render_template('index.html')
@app.post('/api/readings')
def ingest():
    if not KEY or not hmac.compare_digest(request.headers.get('X-API-Key',''),KEY): return jsonify(error='unauthorized'),401
    try: d=validate(request.get_json())
    except (ValueError,TypeError,KeyError): return jsonify(error='invalid telemetry'),400
    with db() as c: c.execute('INSERT INTO readings(ts,voltage,current,temperature) VALUES(?,?,?,?)',(time.time(),*d.values()))
    return jsonify(ok=True),201
@app.get('/api/readings')
def readings():
    with db() as c:
        rows=[dict(r) for r in c.execute('SELECT * FROM readings ORDER BY id DESC LIMIT 120')][::-1]
        baseline=[tuple(r) for r in c.execute('SELECT voltage,current,temperature FROM readings WHERE baseline=1 ORDER BY id DESC LIMIT 500')]
    return jsonify(rows=rows,latest=assess(rows[-1],baseline) if rows else None)
if __name__=='__main__': app.run(host='127.0.0.1',port=5000)
