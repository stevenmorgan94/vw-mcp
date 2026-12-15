# Smoke test 2: a job that fails. Expect ok:false and rolledBack:true; 03-check.py then finds no rectangle.
import vs
vs.Rect(2000, 0, 3000, 500)
vs.SetName(vs.LNewObj(), 'vwmcp-smoke-rollback')
raise RuntimeError('deliberate failure: the rectangle above should be rolled back')
