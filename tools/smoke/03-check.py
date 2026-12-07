# Smoke test 3: expect keep:true (from 01) and rollback:false (02 was undone).
import vs, json
print(json.dumps({'keep': bool(vs.GetObject('vwmcp-smoke-keep')),
                  'rollback': bool(vs.GetObject('vwmcp-smoke-rollback'))}))
