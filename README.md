# Container Terminal in C++

Final pair project for the **Estructura de la Informació** (ESIN, "Data Structures") course at UPC, completed in the Q1 term of the 2025-26 academic year.

A simulation of a container terminal. Containers are stacked in a storage yard with a crane, and the terminal decides where each one goes, moves blocking containers out of the way when one has to be removed, and keeps a waiting area for containers that do not fit. A custom hash table is used to find any container by its registration number in constant average time.

## How it works

- **Yard:** a 3D grid of `n` rows, `m` places per row and up to `h` levels (at most 7). A container of 10, 20 or 30 ft takes 1, 2 or 3 consecutive places on one level, and every place it covers must be supported by a container underneath.
- **Insertion:** the terminal looks for a free position using one of two strategies. If there is no valid position, the container goes to the waiting area.
  - `FIRST_FIT`: the first valid position, scanning by row, place and level.
  - `LLIURE`: the valid position that leaves the least free space around it (best fit), with ties broken by the smallest position.
- **Removal:** to take out a container, every container on top of it is first moved to the waiting area, always choosing the free one with the smallest position. After the removal, the terminal tries to place the waiting containers again.
- **Crane operations:** every insertion, removal and movement between the yard and the waiting area is counted.
- **Fragmentation:** the number of free, supported gaps in the yard that fit exactly one place.

## Code structure

| File | Description |
|---|---|
| `ubicacio` | A location `<row, place, level>`. `<-1,0,0>` means the waiting area and `<-1,-1,-1>` means not found |
| `contenidor` | A container: registration number (uppercase letters and digits) and length (10, 20 or 30) |
| `cataleg<Valor>` | Generic dictionary: a hash table with chained collisions (each list sorted by key). It doubles in size (`2M+1`) when the load factor reaches 0.75 |
| `terminal` | The terminal itself. It uses a `cataleg` to find containers by registration number and a 3D grid for the yard |

Each class has a `.hpp` with the public interface, a `.cpp` (or `.t` for the template) with the implementation, and a `.rep` file with the private representation, which the header includes. Every method is documented with its `Pre`/`Post` conditions and its cost.

## Usage

```cpp
terminal t(2, 6, 3, terminal::estrategia::FIRST_FIT);  // 2 rows, 6 places, 3 levels

t.insereix_contenidor(contenidor("A12345678", 20));
t.insereix_contenidor(contenidor("B87654321", 10));

ubicacio u = t.on("A12345678");   // <0, 0, 0>
ubicacio v = t.on("B87654321");   // <0, 0, 1>, on top of the first container

t.retira_contenidor("A12345678"); // B87654321 goes to the waiting area, then A is removed
```

Invalid input raises an `error` with a specific code (for example `MatriculaIncorrecta` or `MatriculaDuplicada`).

## Build

The project uses the ESIN library (`esin/error`, `esin/util`, `esin/mem_din`, `esin/gen_driver`, plus `libesin_13.3.0_x86-64.so`) and the test driver provided by the course, which are not included in this repository. With the course files in place, the layout expected by the Makefile is:

```
*.hpp, *.cpp, *.rep, cataleg.t   our code
esin/                            course headers (files named error, util, mem_din, gen_driver)
libesin_13.3.0_x86-64.so         course library
tests/                           course test driver (driver_gestterm.cpp), gestterm.err and test cases
Makefile
```

Then:

```bash
make objs    # compile only our own code
make         # build the test driver
make tests   # run the public tests
```

It was built and checked with g++ 13.3.0 (`-std=c++17 -Wall -Wextra`) without warnings.

## Notes

- The hash table grows when it fills up, but it never shrinks.

## Author

Adrián Centeno Castro (developed in pairs)
