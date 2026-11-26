
# ERL-HUB

ERL-HUB (Post-Earthquake Emergency Relief Logistics Hub) is a C++17 command-line simulation and logistics management system designed for multi-agency disaster response. It coordinates central depot supplies, specialized relief vehicles, and urgent medical requests while serving as a comprehensive, practical implementation of OOP and STL concepts.

## Features

- View a relief-operation dashboard
- Manage depot inventory and restock supplies
- View and load relief vehicles
- Dispatch ground, aerial, amphibious, and hybrid medical vehicles
- Add and prioritize emergency medical missions
- View and process the medical mission queue
- View recorded dispatch manifests
- Save and restore inventory and mission data
- Demonstrate object-oriented C++ concepts

## Vehicle Types

| Vehicle | Maximum payload |
|---|---:|
| Ground Convoy | 12,000 kg |
| Aerial Transport | 5,000 kg |
| Amphibious Craft | 3,500 kg |
| Hybrid Mobile Medical Unit | 4,000 kg |

Each vehicle consumes fuel when dispatched. Dispatching a ground convoy to a destination containing the word `blocked` triggers a damaged-corridor error.

## Build and Run

Requirements:

- A C++17-compatible compiler
- Windows, Linux, or macOS

Using GCC or MinGW:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic ERL_HUB.cpp -o erl_hub
./erl_hub
```

On Windows with the executable already built:

```powershell
.\ERL_HUB.exe
```

## Main Menu

The program provides these operations:

1. View dashboard
2. View relief inventory
3. Add a new supply
4. Restock an existing supply
5. View the vehicle fleet
6. Load cargo into a vehicle
7. Dispatch a vehicle
8. Add an emergency medical mission
9. View the medical priority queue
10. Process the highest-priority medical mission
11. View the dispatch manifest
12. Save data to a binary file
13. Demonstrate OOP syllabus concepts
0. Save and exit

## Data Files

The program uses two files in the directory where it is run:

- `erl_hub_data.bin` stores depot inventory and dispatch mission records.
- `erl_hub_incidents.log` records incident, restock, and dispatch events.

Data is loaded automatically when the program starts. Use menu option `12` to save during a session, or option `0` to save and exit.

## C++ Concepts Demonstrated

- Classes, objects, encapsulation, and namespaces
- Abstract classes and virtual functions
- Runtime polymorphism and multiple inheritance
- Composition and custom exception handling
- Function and operator overloading
- References and call-by-reference
- Deep-copy construction and copy assignment
- STL containers, iterators, maps, vectors, and priority queues
- Custom sorting and function objects
- Binary file input/output
- Dynamic memory management
- Custom stream manipulators
