# ------------------------------------------------------------------
#  Makefile de my_sh (CT01)
#
#  make            compile le shell
#  make coverage   compile pour gcov, lance les tests, produit le rapport (CTO02)
#  make doc        génère la documentation doxygen dans doc/ (CTO01)
#  make clean      supprime tout ce qui a été généré
# ------------------------------------------------------------------

NOM      = my_sh

DossierSources = src
DossierEntetes = include
DossierObjets = obj

SOURCES  = $(wildcard $(DossierSources)/*.c)
OBJETS   = $(SOURCES:$(DossierSources)/%.c=$(DossierObjets)/%.o)
DEPENDS  = $(OBJETS:.o=.d)

CC       = gcc
CFLAGS   = -Wall -Wextra -std=c11 -D_POSIX_C_SOURCE=200809L -I$(DossierEntetes)
LDFLAGS  =

.PHONY: all coverage doc clean

all: $(NOM)

$(NOM): $(OBJETS)
	$(CC) $(OBJETS) -o $@ $(LDFLAGS)

# -MMD : gcc écrit un .d par fichier, pour recompiler un .c
# quand un .h qu'il inclut a changé.
$(DossierObjets)/%.o: $(DossierSources)/%.c | $(DossierObjets)
	$(CC) $(CFLAGS) -MMD -c $< -o $@

$(DossierObjets):
	mkdir -p $@

-include $(DEPENDS)

# Couverture : on recompile avec --coverage, on lance les tests,
# puis gcov écrit un fichier .gcov par source dans obj/.
coverage: CFLAGS  += --coverage -O0
coverage: LDFLAGS += --coverage
coverage: clean $(NOM)
	./tests/lancerTests.sh ./$(NOM)
	gcov -o $(DossierObjets) $(SOURCES)
	mkdir -p rapportGcov && mv *.gcov rapportGcov/

doc:
	doxygen Doxyfile

clean:
	rm -rf $(DossierObjets) $(NOM) doc rapportGcov *.gcov
