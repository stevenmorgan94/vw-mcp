# Smoke test 1: a job that should succeed and keep its change (one undo step).
import vs, json
vs.Rect(0, 0, 1000, 500)
h = vs.LNewObj()
vs.SetName(h, 'vwmcp-smoke-keep')
print(json.dumps({'created': h is not None, 'type': vs.GetTypeN(h)}))
