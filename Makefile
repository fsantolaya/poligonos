# Ruta a tu instalación local de GEOS
GEOS_DIR := $(HOME)/geos-local

# Compiladores y flags
CXX := g++
CXXFLAGS := -std=c++17 -g -O0 -Wall -Wextra -I$(GEOS_DIR)/include -I/usr/include
#CFLAGS := -I$(GEOS_DIR)/include -I/usr/include
LDFLAGS := -L$(GEOS_DIR)/lib -lgeos_c -lgeos -Wl,-rpath,$(GEOS_DIR)/lib -L/usr/lib
CPPFLAGS = -std=c++17  -DNDEBUG -w -fcompare-debug-second
DEST := .
OBJECTS = libs/basic.o libs/bitrankw32int.o libs/kTree.o

# Objetivos finales
TARGETS := exam relTop relTop2 storeK2tree testRelationGeos testRelationK2tree

# Regla general para .c
%.o: %.c
	$(CXX) $(CPPFLAGS) -c $< -o $@

all: $(TARGETS)

# Compilación de ejecutables

relTop: relTop.cpp $(OBJECTS) #corresponde al k2tree
	$(CXX) $(CPPFLAGS) $^ -o $(DEST)/relTop -lm 

relTop2: relTop2.cpp $(OBJECTS) #corresponde al k2tree con los metodos super
	$(CXX) $(CPPFLAGS) $^ -o $(DEST)/relTop2 -lm 

testRelationK2tree: testK2tree.cpp $(OBJECTS) #para testear los k2tree
	$(CXX) $(CPPFLAGS) $^ -o $(DEST)/testk2tree -lm 

storeK2tree: storeK2tree.cpp $(OBJECTS) #sirve para generar archivos k2tree (los .kt) 
	$(CXX) $(CPPFLAGS) $^ -o $(DEST)/storeK2tree -lm


exam: exam.cpp  #corresponde a GEOS
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)


testRelationGeos: testGeos.cpp
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)



clean:
	rm -f $(TARGETS)
	rm -f libs/*.o
