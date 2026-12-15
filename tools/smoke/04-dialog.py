# Smoke test 4: opens the Object Preferences dialog (the final True), so the job waits on it.
# While it is open, run vw_bridge_status in a second window: waitingOn should name the dialog and this job.
# Needs Spotlight (Stage Deck). Without it, use any plug-in object name your licence has.
import vs
vs.CreateCustomObjectN('Stage Deck', (0, 0), 0, True)
