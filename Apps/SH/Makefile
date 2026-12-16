############################# Makefile ##########################

LDLIBS=-lm

all: sequential$(EXEC_EXT) openmp$(EXEC_EXT) pthread$(EXEC_EXT) mpi1$(EXEC_EXT) pai$(EXEC_EXT) filho$(EXEC_EXT)
	@echo "DONE!"

test-sequential: sequential$(EXEC_EXT)
	sh ./tests/test_sequential.sh ./sequential$(EXEC_EXT)

sequential$(EXEC_EXT): sequential.c
	$(CC) -o $@ $< $(MACRO) $(CFLAGS) $(LDLIBS)

openmp$(EXEC_EXT): openmp.c
	$(CC) -o $@ $< -fopenmp $(MACRO) $(CFLAGS) $(LDLIBS)

pthread$(EXEC_EXT): pthread.c
	$(CC) -o $@ $< -lpthread $(MACRO) $(CFLAGS) $(LDLIBS)

mpi1$(EXEC_EXT): mpi1.c
	$(MPICC) -o $@ $< $(MACRO) $(CFLAGS) $(LDLIBS)

pai$(EXEC_EXT): pai.c
	$(MPICC) -o $@ $< $(MACRO) $(CFLAGS) $(LDLIBS)

filho$(EXEC_EXT): filho.c
	$(MPICC) -o $@ $< $(MACRO) $(CFLAGS) $(LDLIBS)

#.PHONY: msg
#msg:
#	@echo "COMPILING $(PWD)..."

.PHONY: clean test-sequential
clean:
	rm -rf *.btr
	rm -rf *.x*
	rm -rf sequential
	rm -rf openmp
	rm -rf pthread
	rm -rf mpi1
	rm -rf pai
	rm -rf filho
