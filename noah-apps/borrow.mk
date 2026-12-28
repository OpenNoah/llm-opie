# Sources of other programs: BORROW = the folders to look in, include this after GROUPS.
# Only for the files of GROUPS that are not here. "vpath %.cpp" would also find the moc files that a build leaves in the other
# folder, and the result would depend on what was built before.
$(foreach g,$(GROUPS),$(if $(wildcard $(g).cpp),,$(eval vpath $(g).cpp $(BORROW))))
$(foreach g,$(GROUPS),$(if $(wildcard $(g).h),,$(eval vpath $(g).h $(BORROW))))
