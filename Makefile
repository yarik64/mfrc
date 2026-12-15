
CMAKE  ?= cmake
GEN    ?= Ninja
BLDR   ?= ninja-build
BLDDIR ?= build
OCDCP  ?= ocd/

PRJNME = mfrc_hello
IFACE  = cmsis-dap
BTYPE  = Release


all: docker
build: ninja_build

cmake: CMakeLists.txt
	$(CMAKE) \
		-G $(GEN) \
		-B $(BLDDIR) \
		-DCMAKE_BUILD_TYPE=$(BTYPE) \
		.

ninja_build: cmake
	$(BLDR) -C $(BLDDIR)

flash: build
	openocd \
		-f interface/$(IFACE).cfg \
		-f target/rp2040.cfg \
		-c "adapter speed 1000" \
		-c "program $(BLDDIR)/$(PRJNME).elf verify reset exit"

docker: Dockerfile.alpine
	docker build -f Dockerfile.alpine -t rp2040_car .

clean:
	$(RM) -r $(wildcard ./*~ ./*/*~ $(BLDDIR))

