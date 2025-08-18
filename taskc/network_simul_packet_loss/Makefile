include ../../common/Makefile

URI=http://jeisson.work/concurrente/2025b/material/taskc/prod_cons_pattern/src
WGARGS=-qr -np -nd -R 'index.html*'

# If src/ dir does not exist, get it
src:
	wget $(WGARGS) $(URI)/simulation/ -P src/
	wget $(WGARGS) $(URI)/common/ -P ../common/
	wget $(WGARGS) $(URI)/prodcons/ -P ../common/prodcons/
	ln -s ../../common src/common

debug: src

FLAG += -pthread
DEFS += -DSIMULATION

ARGS = 1000 3 0 -5 1
