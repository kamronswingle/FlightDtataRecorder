# Flight Data Recorder (FDR) Analysis System

A comprehensive flight data recording, generation, parsing, and analysis toolkit for aerospace applications. This system simulates realistic flight data, detects anomalies, identifies flight phases, and generates detailed reports with visualizations.

## Features

### Data Generation (`generator.cpp`)
- **JSON-based Flight Profiles**: Define custom flight scenarios with multiple phases
- **Realistic Physics Simulation**: Accurate altitude, speed, heading, and position calculations
- **Turbulence Modeling**: Configurable atmospheric disturbances
- **Engine Performance**: Dynamic RPM and fuel flow simulation
- **Great Circle Distance Calculation**: Accurate geodesic distance computation

### Data Analysis (`analyzer.cpp`)
- **Automated Flight Phase Detection**: Identifies ground, takeoff, climb, cruise, descent, and landing phases
- **Comprehensive Anomaly Detection**:
  - Hard landing detection
  - Extreme descent rates (potential crash detection)
  - Rapid deceleration at low altitude
  - High-speed terrain proximity warnings (GPWS alerts)
  - Ground impact detection
  - Overspeed warnings
  - Stall warnings
  - Excessive climb/descent rates
  - Rapid altitude changes
  - Excessive bank angles
  - Engine anomalies
- **Performance Metrics**:
  - Maximum altitude and speed
  - Average fuel flow and total fuel consumption
  - Fuel efficiency (lbs/nm)
  - Distance traveled
- **Landing Analysis**: Touchdown evaluation with quality assessment
- **Detailed Report Generation**: Professional text-based analysis reports

### Data Parsing & Validation (`parser.cpp`)
- **CSV Data Ingestion**: Robust parsing with error handling
- **Real-time Validation**: Range checking for all flight parameters
- **Data Quality Metrics**: Track valid, invalid, and corrupted records
- **Statistical Analysis**: Min/max/average calculations for key parameters
- **Comprehensive Error Reporting**: Detailed validation error logs

### Visualization (`visualizer.py`)
- **Flight Analysis Overview**: Multi-panel dashboard with altitude, speed, vertical speed, engine RPM, and fuel flow
- **3D Flight Path**: Interactive 3D trajectory visualization with altitude color gradient
- **Aircraft Attitude Charts**: Pitch and roll angle analysis
- **Phase Detection Visualization**: Color-coded flight phase timeline
- **High-Resolution Exports**: 300 DPI PNG outputs for reports and presentations

## Requirements

### C++ Components
- **Compiler**: C++14 or later (g++, clang++, MSVC)
- **Standard Library**: Full C++ standard library support
- **JSON Library**: [nlohmann/json](https://github.com/nlohmann/json) v3.12.0 (included as `json.hpp`)

### Python Visualization
- Python 3.7+
- Required packages:
  ```bash
  pip install pandas matplotlib numpy
  ```

## Installation

### 1. Clone or Download the Repository
```bash
git clone <repository-url>
cd flight-data-recorder
```

### 2. Compile C++ Programs

**With Makefile:**
```bash
make
```

**Not Using Makefile**

**On Linux/macOS:**
```bash
g++ -std=c++14 generator.cpp -o generator
g++ -std=c++14 analyzer.cpp -o analyzer
g++ -std=c++14 parser.cpp -o parser
```

**On Windows (with MinGW):**
```bash
g++ -std=c++14 generator.cpp -o generator.exe
g++ -std=c++14 analyzer.cpp -o analyzer.exe
g++ -std=c++14 parser.cpp -o parser.exe
```

**On Windows (with MSVC):**
```bash
cl /EHsc /std:c++14 generator.cpp
cl /EHsc /std:c++14 analyzer.cpp
cl /EHsc /std:c++14 parser.cpp
```

### 3. Install Python Dependencies
```bash
pip install pandas matplotlib numpy
```

## Usage

### Complete Workflow Example

#### 1. Generate Flight Data
Create a JSON flight profile (e.g., `flight_profile.json`):
```json
{
  "flight_info": {
    "name": "Commercial Flight - Normal Operations"
  },
  "initial_conditions": {
    "latitude": 33.9425,
    "longitude": -118.4081
  },
  "phases": [
    {
      "name": "ground",
      "duration": 300,
      "target_altitude": 0,
      "airspeed": 0,
      "heading": 270,
      "pitch": 0,
      "roll": 0,
      "engine_rpm": 25,
      "fuel_flow": 800
    },
    {
      "name": "takeoff",
      "duration": 60,
      "target_altitude": 1500,
      "initial_airspeed": 0,
      "final_airspeed": 180,
      "heading": 270,
      "pitch": 15,
      "roll": 0,
      "engine_rpm_range": [90, 100],
      "fuel_flow_range": [8000, 12000]
    },
    {
      "name": "climb",
      "duration": 600,
      "target_altitude": 35000,
      "initial_airspeed": 180,
      "final_airspeed": 280,
      "heading": 270,
      "pitch": 8,
      "roll": 0,
      "engine_rpm": 95,
      "fuel_flow": 10000
    },
    {
      "name": "cruise",
      "duration": 3600,
      "target_altitude": 35000,
      "airspeed": 280,
      "heading": 270,
      "pitch": 0,
      "roll": 0,
      "engine_rpm": 85,
      "fuel_flow": 7500,
      "turbulence": {
        "enabled": true,
        "altitude_variation": 200,
        "frequency": 0.05
      }
    },
    {
      "name": "descent",
      "duration": 600,
      "target_altitude": 2000,
      "initial_airspeed": 280,
      "final_airspeed": 160,
      "heading": 270,
      "pitch": -3,
      "roll": 0,
      "engine_rpm_range": [70, 60],
      "fuel_flow_range": [5000, 3000]
    },
    {
      "name": "landing",
      "duration": 120,
      "target_altitude": 0,
      "initial_airspeed": 160,
      "final_airspeed": 130,
      "heading": 270,
      "pitch": -2,
      "roll": 0,
      "engine_rpm": 50,
      "fuel_flow": 2500
    }
  ]
}
```

Some sample json files have been included if you do not have a method for obtaining them, nor want to spend the time to create them manually.

Run the generator:
```bash
./generator flight_profile.json flight_data.csv
```
For example: (If you have subfolders)
```bash
./generator flight_profiles/crash_scenario.json output/flight_data.csv
```

#### 2. Parse and Validate Data
```bash
./parser flight_data.csv
```

#### 3. Analyze Flight Data
```bash
./analyzer flight_data.csv flight_report.txt
```

This will:
- Detect all flight phases
- Identify anomalies
- Generate a detailed text report
- Automatically create visualizations (if Python is available)

#### 4. View Results
- **Text Report**: `flight_report.txt`
- **Visualizations**: `visualizations/` directory
  - `flight_analysis_overview.png` - Main dashboard
  - `flight_analysis_3d_path.png` - 3D flight trajectory
  - `flight_analysis_attitude.png` - Pitch and roll charts
  - `flight_analysis_phases.png` - Phase detection timeline

### Manual Visualization Generation
If you want to generate visualizations separately:
```bash
python visualizer.py flight_data.csv visualizations
```

## Output Examples

### Sample Flight Report
```
========================================
    FLIGHT DATA RECORDER ANALYSIS
========================================

FLIGHT SUMMARY
----------------------------------------
Total Duration: 85.00 minutes
Total Data Points: 5100
Start Position: 33.9425°N, 118.4081°W
End Position: 34.5321°N, 120.8765°W
Distance: 142.3 nm

FLIGHT PHASE BREAKDOWN
----------------------------------------
Ground: 5.00 minutes (0s - 300s)
Takeoff: 1.00 minutes (300s - 360s)
Climb: 10.00 minutes (360s - 960s)
Cruise: 60.00 minutes (960s - 4560s)
Descent: 10.00 minutes (4560s - 5160s)
Landing: 2.00 minutes (5160s - 5280s)

ANOMALY DETECTION
----------------------------------------
Total Anomalies Detected: 3
  Critical: 0
  High: 1
  Medium: 2
  Low: 0

DETAILED ANOMALY LIST
----------------------------------------
[MEDIUM] @ 35.2 min - Overspeed: Airspeed: 315.2 kts
[HIGH] @ 72.8 min - Excessive Descent Rate: Vertical speed: -4250 fpm at altitude
[MEDIUM] @ 80.5 min - Excessive Bank Angle: Roll angle: 42.5°

PERFORMANCE METRICS
----------------------------------------
Max Altitude: 35000 ft
Max Ground Speed: 300 kts
Average Fuel Flow: 7250 lbs/hr
Total Fuel Used: 10270 lbs
Fuel Efficiency: 72.2 lbs/nm

LANDING ANALYSIS
----------------------------------------
Touchdown Time: 88.00 minutes
Touchdown Vertical Speed: -350 fpm
Touchdown Ground Speed: 125 kts
Touchdown Position: 34.5321°N, 120.8765°W
Landing Quality: Good
```

## Customization

### Adding Custom Anomaly Detection Rules
Edit `analyzer.cpp` in the `detectAnomalies()` function:
```cpp
// Example: Add custom overspeed threshold for low altitude
if (point.altitude < 5000 && point.airspeed > 250) {
    Anomaly anom;
    anom.type = "Low Altitude Overspeed";
    anom.index = i;
    anom.timestamp = point.timestamp;
    anom.description = "Exceeding 250 kts below 5000 ft";
    anom.severity = "HIGH";
    anomalies.push_back(anom);
}
```

### Modifying Validation Limits
Edit `parser.cpp` in the `ValidationLimits` struct:
```cpp
struct ValidationLimits {
    double minAltitude = -1000;
    double maxAltitude = 60000;
    double maxAirspeed = 600;  // Adjust as needed
    // ... other limits
};
```

### Creating Custom Flight Profiles
Flight profiles use JSON with the following structure:
- **flight_info**: Metadata about the flight
- **initial_conditions**: Starting position (latitude/longitude)
- **phases**: Array of flight phases with parameters:
  - `name`: Phase identifier
  - `duration`: Length in seconds
  - `target_altitude`: Desired altitude in feet
  - `airspeed` or `initial_airspeed`/`final_airspeed`: Speed in knots
  - `heading`: Direction in degrees (0-360)
  - `pitch`: Nose angle in degrees
  - `roll`: Bank angle in degrees
  - `engine_rpm` or `engine_rpm_range`: Engine power (0-100%)
  - `fuel_flow` or `fuel_flow_range`: Fuel consumption in lbs/hr
  - `turbulence`: Optional atmospheric effects

## Data Format

### CSV Structure
All programs use the following CSV format:

| Field | Unit | Description |
|-------|------|-------------|
| timestamp | seconds | Time since flight start |
| latitude | degrees | Latitude (positive = North) |
| longitude | degrees | Longitude (negative = West) |
| altitude | feet | Height above sea level |
| airspeed | knots | Speed through air mass |
| groundspeed | knots | Speed over ground |
| heading | degrees | Direction (0-360, 0=North) |
| pitch | degrees | Nose up/down angle |
| roll | degrees | Bank angle |
| vertical_speed | feet/min | Rate of climb/descent |
| engine_RPM | percent | Engine power (0-100%) |
| fuel_flow | lbs/hour | Fuel consumption rate |

## Use Cases

- **Aerospace Safety Analysis**: Investigate flight incidents and accidents
- **Flight Training**: Generate training scenarios with various anomalies
- **Aircraft Performance Testing**: Simulate and analyze test flights
- **Research**: Study flight dynamics and anomaly patterns
- **Certification**: Generate test data for regulatory compliance
- **Education**: Teach aviation, aerospace engineering, and data analysis

## Testing

### Generate Test Data
Create various test scenarios:
```bash
# Normal flight
./generator profiles/normal_flight.json data/normal.csv

# Emergency descent
./generator profiles/emergency_descent.json data/emergency.csv

# Engine failure
./generator profiles/engine_failure.json data/engine_failure.csv
```

### Run Complete Analysis
```bash
./analyzer data/normal.csv reports/normal_report.txt
./analyzer data/emergency.csv reports/emergency_report.txt
```

## Credits

This project uses the excellent **JSON for Modern C++** library by Niels Lohmann:

- **Library**: [nlohmann/json](https://github.com/nlohmann/json)
- **Version**: 3.12.0
- **Author**: Niels Lohmann
- **License**: MIT License
- **Website**: https://json.nlohmann.me

The library provides seamless JSON parsing and serialization for C++, making flight profile configuration simple and intuitive.

## License

This project is provided as-is for educational and research purposes. The `json.hpp` library is licensed under the MIT License by Niels Lohmann.

## Troubleshooting

### Common Issues

**Issue**: `json.hpp` not found during compilation
```bash
# Solution: Ensure json.hpp is in the same directory as generator.cpp
# Or specify include path:
g++ -std=c++14 -I./include generator.cpp -o generator
```

**Issue**: Python visualizations not generating
```bash
# Solution: Install required packages
pip install --upgrade pandas matplotlib numpy

# Or use conda:
conda install pandas matplotlib numpy
```

**Issue**: "Permission denied" on Linux/macOS
```bash
# Solution: Make executables runnable
chmod +x generator analyzer parser
```

**Issue**: Visualization window shows blank/corrupted 3D plot
```bash
# Solution: Update matplotlib
pip install --upgrade matplotlib
```

## Future Enhancements

- GUI based interaction
- Real-time data streaming support
- Integration with actual FDR hardware
- Machine learning-based anomaly prediction
- Multi-aircraft formation analysis
- Weather data integration
- Interactive web-based visualization dashboard
- Database storage for large-scale analysis
- Comparative flight analysis tools

## Support

For questions, issues, or contributions, please open an issue on the project repository or contact the development team.

---

**Developed for aerospace analysis, research, and education.**