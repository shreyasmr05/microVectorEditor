
# Vector Editor (COP 290)

A lightweight vector graphics editor built in C++ using the Qt framework. This application allows users to create, edit, and save SVG diagrams.

## Features
- **Shapes**: Rectangle (Standard & Rounded), Circle, Line, Hexagon, Freehand Sketch, and Text.
- **Tools**: Selection (Manual `contains` logic), Move, Scale, and Stroke/Fill adjustment.
- **Operations**: Undo/Redo stacks, Cut/Copy/Paste, and File I/O (New, Open, Save, Save As).



## Build Instructions
1. Open a terminal in the project directory.
2. Create a build directory:
```bash
mkdir build
cd build
```


3. Generate the build files:
```bash
cmake ..

```


4. Compile the project:
```
make

```



## Running the Application

After building, run the executable:\
for LINUX: 
```bash
./COP1
```
for MACOS:
```bash
./COP1.app/Contents/MacOS/COP1
```

---



