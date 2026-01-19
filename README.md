# Resource Allocator

A C++ Qt application designed to simulate, visualize, and compare various resource allocation algorithms. This tool allows users to define resources and user demands, apply different allocation strategies, and evaluate their performance based on utilization and fairness metrics.

## Features

- **Configuration**:
  - Define multiple resources with specific capacities.
  - Define multiple users with specific resource demands and priorities.
- **Allocation Strategies**:
  - **Static Allocation**: Fixed allocation based on pre-defined rules.
  - **Dynamic Allocation**: Allocation adjusts based on current demand.
  - **Max-Min Fairness**: Maximizes the allocation of the user with the minimum allocation.
  - **Priority Allocation**: Allocates resources based on user priority.
  - **Weighted Fair Queueing (WFQ)**: Resource distribution proportional to weights.
  - **Dominant Resource Fairness (DRF)**: Fairness allocation for multi-resource environments.
- **Analysis & Visualization**:
  - Detailed result tables showing allocated resources per user.
  - Performance metrics:
    - **Total Utilization**: Overall efficiency of resource usage.
    - **Jain's Fairness Index**: Measure of the fairness of the allocation.
  - **Comparative Analysis**: Run all strategies simultaneously to compare results side-by-side in a grid view.

## Dependencies

- **C++17** compatible compiler
- **CMake** (3.16 or higher)
- **Qt** (Qt 5 or Qt 6) - with Widgets module

## Build Instructions

1.  **Clone the repository** (if applicable) or navigate to the project directory.

2.  **Create a build directory**:
    ```bash
    mkdir build
    cd build
    ```

3.  **Configure the project with CMake**:
    ```bash
    cmake ..
    ```
    *Note: CMake will automatically find your Qt installation. If you have multiple versions or a custom installation, you may need to set `CMAKE_PREFIX_PATH`.*

4.  **Build the application**:
    ```bash
    make
    ```

## Usage

1.  From the build directory, run the executable:
    ```bash
    ./ressources_alloc
    ```
2.  **Steps**:
    - **Configure**: Set the number of resources and users. Input capacities, priorities, and demands in the tables.
    - **Run**: Click "Comparer les Strategies" to see a side-by-side comparison of all algorithms, or go to the logical selection screen to run a specific strategy.
    - **Analyze**: Review the allocation tables and the utilization/fairness metrics provided for each strategy.

## File Structure

- `src/`: C++ source files (.cpp) including main application logic (`mainwindow.cpp`) and algorithm implementations.
- `include/`: Header files (.h) for strategies and the main window.
- `forms/`: Qt Ui files (.ui).
- `CMakeLists.txt`: CMake build configuration.

## License

[Specify License Here, e.g., MIT]
