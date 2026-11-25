# Worktree-style sub-build: cwd is /conker/.scratch/sub, so dkd must NOT lock it (classify_make -> none).
ID ?= x
SLEEP ?= 0.1

all:
	@python3 /conker/fx/ev.py run unlocked $(ID) $(SLEEP)
