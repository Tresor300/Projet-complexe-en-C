# Le nom du programme final que l'on veut créer
EXEC = thermostat_sim

# La liste de tous tes fichiers à compiler
SRC = consigne.c visualisationT.c visualisationC.c regulation.c simulateur.c test_sim.c

# La règle pour tout assembler
all:
	gcc $(SRC) -o $(EXEC)

# La règle pour faire le ménage
clean:
	rm -f $(EXEC)