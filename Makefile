# ==========================================================================
# algos-c : commandes principales
#
#   make              compile la bibliothèque et le programme « metro »
#   make test         tests avec détection d'erreurs mémoire (ASan + UBSan)
#   make memcheck     tests sous Valgrind (fuites, accès invalides)
#   make demo         lance l'exemple d'itinéraire
#   make exercise-queue / exercise-hashmap     lance les tests de VOTRE solution
#   make solution-queue / solution-hashmap     lance les tests sur la solution fournie
#   make clean
#
# Options : CC=clang   WERROR=1 (les avertissements deviennent des erreurs)
# ==========================================================================

CC      ?= cc
BUILD   ?= build/release
OPT     ?= -O2
EXTRA   ?=

CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion \
           $(OPT) $(EXTRA) -Iinclude $(if $(WERROR),-Werror)
LDFLAGS := $(EXTRA)

SAN_FLAGS := -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer

LIB_SRC  := $(wildcard src/*.c)
LIB_OBJ  := $(LIB_SRC:src/%.c=$(BUILD)/src/%.o)
LIB      := $(BUILD)/libalgos.a
TEST_SRC := $(wildcard tests/test_*.c)
TEST_BIN := $(TEST_SRC:tests/%.c=$(BUILD)/tests/%)
METRO    := $(BUILD)/metro

.PHONY: all test memcheck run-tests run-valgrind demo demo-check verify-solutions clean

all: $(LIB) $(METRO)

# --- compilation -----------------------------------------------------------

$(BUILD)/src/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(LIB): $(LIB_OBJ)
	@mkdir -p $(dir $@)
	ar rcs $@ $^

$(METRO): apps/metro.c $(LIB)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< $(LIB) -o $@ $(LDFLAGS)

$(BUILD)/tests/%: tests/%.c tests/test.h $(LIB)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -Itests $< $(LIB) -o $@ $(LDFLAGS)

-include $(LIB_OBJ:.o=.d)

# --- tests -----------------------------------------------------------------

run-tests: $(TEST_BIN)
	@set -e; for t in $(TEST_BIN); do echo "== $$t"; $$t; done

run-valgrind: $(TEST_BIN)
	@set -e; for t in $(TEST_BIN); do echo "== valgrind $$t"; \
		valgrind -q --error-exitcode=1 --leak-check=full --errors-for-leak-kinds=all $$t; done

test:
	@$(MAKE) --no-print-directory BUILD=build/san OPT="$(SAN_FLAGS)" run-tests
	@echo "OK : tous les tests passent (sans erreur mémoire)."

memcheck:
	@$(MAKE) --no-print-directory BUILD=build/valgrind OPT="-O0 -g" run-valgrind
	@echo "OK : Valgrind ne signale aucune erreur."

# --- démonstration ---------------------------------------------------------

demo: $(METRO)
	$(METRO) data/reseau.txt Centrale Aéroport
	@echo
	$(METRO) data/reseau.txt Centrale Aéroport --arrets

demo-check: $(METRO)
	@$(METRO) data/reseau.txt Centrale Aéroport | grep -q "Total : 21 min, 4 trajets"
	@$(METRO) data/reseau.txt Centrale Aéroport --arrets | grep -q "Total : 22 min, 2 trajets"
	@$(METRO) data/reseau.txt Centrale Inexistante >/dev/null 2>&1; test $$? -eq 1
	@echo "OK : la démonstration donne les résultats attendus."

# --- exercices -------------------------------------------------------------
# exercise-NOM : compile exercises/NOM/NOM.c (VOTRE code) avec les tests.
# solution-NOM : même chose avec la solution fournie dans solutions/NOM/NOM.c.

exercise-%:
	@mkdir -p build
	$(CC) -std=c11 -Wall -Wextra -Wpedantic $(SAN_FLAGS) -Iexercises/$* -Itests \
		exercises/$*/$*.c exercises/$*/test_$*.c -o build/exercise-$*
	./build/exercise-$*

solution-%:
	@mkdir -p build
	$(CC) -std=c11 -Wall -Wextra -Wpedantic $(SAN_FLAGS) -Iexercises/$* -Itests \
		solutions/$*/$*.c exercises/$*/test_$*.c -o build/solution-$*
	./build/solution-$*

verify-solutions:
	@$(MAKE) --no-print-directory solution-queue solution-hashmap

clean:
	rm -rf build
