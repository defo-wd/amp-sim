FAUST     := faust
FAUST_CPP := $(FAUST) -lang cpp -a minimal.cpp
OUT_DIR   := ../cpp/generated

DSPS := preamp tonestack cabinet ampsim
HDRS := $(addprefix $(OUT_DIR)/, $(addsuffix .hpp, $(DSPS)))

.PHONY: all clean check

all: $(HDRS)
	@echo "✓ C++ headers generated in $(OUT_DIR)/"

$(OUT_DIR):
	mkdir -p $@

$(OUT_DIR)/%.hpp: %.dsp | $(OUT_DIR)
	$(FAUST) -lang cpp -cn $(basename $(notdir $<)) $< -o $@
	@echo "  → $@"

clean:
	rm -rf $(OUT_DIR)

# Validate Faust syntax without generating C++
check:
	@for dsp in $(DSPS); do \
	    echo -n "  checking $$dsp.dsp ... "; \
	    $(FAUST) -lang cpp $$dsp.dsp -o /dev/null 2>&1 \
	        && echo "OK" || echo "FAILED"; \
	done
