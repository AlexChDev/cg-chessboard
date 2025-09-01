MAKE = make

TAR = tar -czf
PACKAGE_NAME = chess.tar.gz

all: build_engine build_client

build_engine: 
	$(MAKE) -C engine all

build_client: build_engine
	$(MAKE) -C client all

test: build_engine
	$(MAKE) -C test all  
	./test/bin/Debug/test

package: build_engine build_client
	cp client/bin/Release/client client/
	cp engine/bin/Release/libengine.so client/
	$(TAR) $(PACKAGE_NAME) client/client client/libengine.so scene/ 

clean: clean_engine clean_client clean_tests

clean_engine: 
	$(MAKE) -C engine clean

clean_client: 
	$(MAKE) -C client clean

clean_tests: 
	$(MAKE) -C test clean  

.PHONY: clean_engine clean_client clean_tests