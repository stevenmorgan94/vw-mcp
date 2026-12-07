# Smoke test 5: run with --opts '{"timeoutSec":3}'. Expect a guard timeout after ~3 s and rolledBack:true.
import vs
vs.Rect(4000, 0, 5000, 500)
while True:
    pass
