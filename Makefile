
GEN    = Ninja
BLDDIR = build
OCDCP  = ocd/
PRJNME = mfrc_hello
IFACE  = cmsis-dap




build: cmake ninja_build


cmake: CMakeLists.txt
	cmake . \
		-G $(GEN) \
		-B $(BLDDIR) \
		-DCMAKE_BUILD_TYPE=Debug


ninja_build:
	ninja-build -C $(BLDDIR)


flash: build
	openocd \
		-f interface/$(IFACE).cfg \
		-f target/rp2040.cfg \
		-c "adapter speed 5000" \
		-c "program $(BLDDIR)/$(PRJNME).elf verify reset exit"


clean:
	$(RM) -r $(wildcard ./*~ ./src/*~ $(BLDDIR))

