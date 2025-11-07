### CS3339 HW3 Cache Simulator

# Submission
- DeAndre Johnson (hyx3)

# How to Compile

Use the **GNU C++ compiler (`g++`)** to build the program.

## Open Command Prompt, Powershell or Bash Terminal in file location and type:
1) Compile the program using the GNU C++ compiler:
   g++ cachesim.cpp -o cachesim
   - Or, to use the C++17 language standard explicitly:
     g++ -std=c++17 cachesim.cpp -o cachesim

2) In the same terminal or command prompt window, run the program using this format:
   ./cachesim <num_entries> <associativity> <memory_reference_file>

   Example:
   ./cachesim 4 2 input0.txt
