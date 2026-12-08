.PHONY: print-version version-bump

# tr drops the closing paren of project(...)
CUR_VERSION = $(shell awk '/^project.rdf4cpp VERSION/ {print $$3}' CMakeLists.txt | tr -dc '0-9.')
VERSION ?= $(shell echo $(CUR_VERSION) | awk -F. '{print $$1"."$$2"."$$3+1}')

print-version:
	@echo $(CUR_VERSION)

# usage: make version-bump [VERSION=x.y.z]; defaults to the next patch version
version-bump:
	# runs first: a failure here leaves the version files untouched
	scripts/update-changelog.sh $(CUR_VERSION) $(VERSION)
	sed -i 's/VERSION $(CUR_VERSION))$$/VERSION $(VERSION))/' CMakeLists.txt
	sed -i 's|^rdf4cpp/$(CUR_VERSION)$$|rdf4cpp/$(VERSION)|' README.md
