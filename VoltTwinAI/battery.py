import math
from sklearn.ensemble import IsolationForest
def soc(voltage):
    curve=[(3.2,0),(3.5,10),(3.7,35),(3.85,65),(4.0,85),(4.2,100)]
    for (a,x),(b,y) in zip(curve,curve[1:]):
        if voltage<=b: return round(max(0,x+(voltage-a)*(y-x)/(b-a)),1)
    return 100.0
def validate(d):
    out={k:float(d[k]) for k in ('voltage','current','temperature')}
    if not all(math.isfinite(v) for v in out.values()): raise ValueError('nonfinite')
    if not 0<=out['voltage']<=6 or abs(out['current'])>10 or not -40<=out['temperature']<=100: raise ValueError('range')
    return out
def assess(d, baseline):
    alerts=[]
    if d['voltage']>4.25: alerts.append('high voltage')
    if d['voltage']<3.2: alerts.append('low voltage')
    if d['temperature']>45: alerts.append('high temperature')
    if abs(d['current'])>1: alerts.append('high current (demo threshold)')
    score=None
    if len(baseline)>=30:
        model=IsolationForest(random_state=42,contamination=0.05,n_estimators=50)
        model.fit(baseline)
        score=float(model.decision_function([[d[k] for k in ('voltage','current','temperature')]])[0])
        if score<0: alerts.append('statistical anomaly')
    return {'soc':soc(d['voltage']),'power':round(d['voltage']*d['current'],3),'alerts':alerts,'score':score}
