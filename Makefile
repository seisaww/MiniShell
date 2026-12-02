# ------------------------------------------------------------------
#  Makefile de my_sh (CT01)
#
#  make            compile le shell
#  make debug      compile avec les symboles de débogage (gdb, valgrind)
#  make coverage   compile pour gcov, lance les tests, produit le rapport
#  make doc        génère la documentation doxygen dans doc/
#  make man        affiche la page de manuel
#  make clean      supprime les fichiers objets
#  make fclean     supprime tout ce qui a été généré
#  make re         recompile tout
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

.PHONY: all debug coverage doc man clean fclean re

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

debug: CFLAGS += -g -O0 -DDEBUG
debug: fclean $(NOM)

# Couverture : on recompile avec --coverage, on lance les tests,
# puis gcov écrit un fichier .gcov par source dans obj/.
coverage: CFLAGS  += --coverage -O0
coverage: LDFLAGS += --coverage
coverage: fclean $(NOM)
	./tests/lancerTests.sh ./$(NOM)
	gcov -o $(DossierObjets) $(SOURCES)
	mkdir -p rapportGcov && mv *.gcov rapportGcov/

doc:
	doxygen Doxyfile

man:
	man ./man/$(NOM).1

clean:
	rm -rf $(DossierObjets)

fclean: clean
	rm -rf $(NOM) doc rapportGcov *.gcov

re: fclean all
