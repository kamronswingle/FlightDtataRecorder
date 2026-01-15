#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>
#include <iomanip>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

using namespace std;

struct FlightDataPoint {
    double timestamp;
    double latitude;
    double longitude;
    double altitude;
    double airspeed;
    double groundspeed;
    double heading;
    double pitch;
    double roll;
    double verticalSpeed;
    double engineRPM;
    double fuelFlow;
};

enum FlightPhase {
    GROUND,
    TAKEOFF,
    CLIMB,
    CRUISE,
    DESCENT,
    LANDING,
    UNKNOWN
};

struct PhaseSegment {
    FlightPhase phase;
    int startIndex;
    int endIndex;
    double duration;
    double startTime;
    double endTime;
};

struct Anomaly {
    string type;
    int index;
    double timestamp;
    string description;
    string severity; // "LOW", "MEDIUM", "HIGH", "CRITICAL"
};

class FlightAnalyzer {
private:
    vector<FlightDataPoint> flightData;
    vector<PhaseSegment> phases;
    vector<Anomaly> anomalies;

public:
    bool loadCSV(const string& filename) {
        ifstream file(filename);
        
        if (!file.is_open()) {
            cerr << "Error: Could not open file " << filename << endl;
            return false;
        }

        string line;
        
        // Skip header
        getline(file, line);

        // Read data
        while (getline(file, line)) {
            FlightDataPoint point = parseLine(line);
            flightData.push_back(point);
        }

        file.close();
        
        cout << "Loaded " << flightData.size() << " data points." << endl;
        return true;
    }

    void analyze() {
        if (flightData.empty()) {
            cerr << "No data to analyze!" << endl;
            return;
        }

        cout << "\n=== Running Flight Analysis ===" << endl;
        
        detectFlightPhases();
        detectAnomalies();
        
        cout << "Analysis complete!" << endl;
    }

    void generateReport(const string& outputFile) {
        ofstream report(outputFile);
        
        if (!report.is_open()) {
            cerr << "Error: Could not create report file" << endl;
            return;
        }

        report << "========================================" << endl;
        report << "    FLIGHT DATA RECORDER ANALYSIS" << endl;
        report << "========================================" << endl;
        report << endl;

        // Flight Summary
        report << "FLIGHT SUMMARY" << endl;
        report << "----------------------------------------" << endl;
        report << "Total Duration: " << (flightData.back().timestamp / 60.0) 
               << " minutes" << endl;
        report << "Total Data Points: " << flightData.size() << endl;
        report << "Start Position: " << flightData.front().latitude << "°N, " 
               << abs(flightData.front().longitude) << "°W" << endl;
        report << "End Position: " << flightData.back().latitude << "°N, " 
               << abs(flightData.back().longitude) << "°W" << endl;
        report << "Distance: " << calculateTotalDistance() << " nm" << endl;
        report << endl;

        // Phase Analysis
        report << "FLIGHT PHASE BREAKDOWN" << endl;
        report << "----------------------------------------" << endl;
        for (const auto& phase : phases) {
            report << phaseToString(phase.phase) << ": " 
                   << (phase.duration / 60.0) << " minutes "
                   << "(" << phase.startTime << "s - " << phase.endTime << "s)" 
                   << endl;
        }
        report << endl;

        // Anomaly Report
        report << "ANOMALY DETECTION" << endl;
        report << "----------------------------------------" << endl;
        report << "Total Anomalies Detected: " << anomalies.size() << endl;
        
        if (anomalies.empty()) {
            report << "No anomalies detected. Flight within normal parameters." << endl;
        } else {
            // Group by severity
            int critical = 0, high = 0, medium = 0, low = 0;
            for (const auto& anom : anomalies) {
                if (anom.severity == "CRITICAL") critical++;
                else if (anom.severity == "HIGH") high++;
                else if (anom.severity == "MEDIUM") medium++;
                else if (anom.severity == "LOW") low++;
            }
            
            report << "  Critical: " << critical << endl;
            report << "  High: " << high << endl;
            report << "  Medium: " << medium << endl;
            report << "  Low: " << low << endl;
            report << endl;
            
            report << "DETAILED ANOMALY LIST" << endl;
            report << "----------------------------------------" << endl;
            for (const auto& anom : anomalies) {
                report << "[" << anom.severity << "] " 
                       << "@ " << (anom.timestamp / 60.0) << " min - "
                       << anom.type << ": " << anom.description << endl;
            }
        }
        report << endl;

        // Performance Metrics
        report << "PERFORMANCE METRICS" << endl;
        report << "----------------------------------------" << endl;
        
        double maxAlt = getMaxAltitude();
        double maxSpeed = getMaxGroundSpeed();
        double avgFuelFlow = getAverageFuelFlow();
        double totalFuel = getTotalFuelUsed();
        
        report << "Max Altitude: " << maxAlt << " ft" << endl;
        report << "Max Ground Speed: " << maxSpeed << " kts" << endl;
        report << "Average Fuel Flow: " << avgFuelFlow << " lbs/hr" << endl;
        report << "Total Fuel Used: " << totalFuel << " lbs" << endl;
        report << "Fuel Efficiency: " << (totalFuel / calculateTotalDistance()) 
               << " lbs/nm" << endl;
        report << endl;

        // Landing Analysis
        analyzeLanding(report);

        report << "========================================" << endl;
        report << "         END OF REPORT" << endl;
        report << "========================================" << endl;

        report.close();
        cout << "Report generated: " << outputFile << endl;
    }

    void printSummary() {
        cout << "\n=== Analysis Summary ===" << endl;
        cout << "Flight Phases Detected: " << phases.size() << endl;
        cout << "Anomalies Found: " << anomalies.size() << endl;
        
        if (!anomalies.empty()) {
            cout << "\nTop Anomalies:" << endl;
            int count = 0;
            for (const auto& anom : anomalies) {
                if (count >= 5) break;
                cout << "  [" << anom.severity << "] " << anom.type 
                     << " at " << (anom.timestamp / 60.0) << " min" << endl;
                count++;
            }
        }
    }

    void generateVisualizations(const string& csvFile) {
        cout << "\nGenerating visualizations..." << endl;

        #ifdef _WIN32
            system("if not exist visualizations mkdir visualizations");
        #else
            system("mkdir -p visualizations");
        #endif

        string command = "python visualizer.py " + csvFile;
        int result = system(command.c_str());

        if (result == 0) {
            cout << "Visualizations created successfully in visualizations/ folder!" << endl;
        } else {
            cout << "Warning: Could not generate visualizations. Make sure Python and required libraries are installed." << endl;
        }
    }

private:
    FlightDataPoint parseLine(const string& line) {
        FlightDataPoint point;
        stringstream ss(line);
        string token;
        
        getline(ss, token, ','); point.timestamp = stod(token);
        getline(ss, token, ','); point.latitude = stod(token);
        getline(ss, token, ','); point.longitude = stod(token);
        getline(ss, token, ','); point.altitude = stod(token);
        getline(ss, token, ','); point.airspeed = stod(token);
        getline(ss, token, ','); point.groundspeed = stod(token);
        getline(ss, token, ','); point.heading = stod(token);
        getline(ss, token, ','); point.pitch = stod(token);
        getline(ss, token, ','); point.roll = stod(token);
        getline(ss, token, ','); point.verticalSpeed = stod(token);
        getline(ss, token, ','); point.engineRPM = stod(token);
        getline(ss, token, ','); point.fuelFlow = stod(token);
        
        return point;
    }

    void detectFlightPhases() {
        if (flightData.empty()) return;
        
        cout << "Detecting flight phases..." << endl;
        
        FlightPhase currentPhase = GROUND;
        int phaseStart = 0;
        
        for (size_t i = 1; i < flightData.size(); i++) {
            FlightPhase detectedPhase = classifyPhase(i);
            
            // Phase transition detected
            if (detectedPhase != currentPhase) {
                // Save previous phase
                PhaseSegment segment;
                segment.phase = currentPhase;
                segment.startIndex = phaseStart;
                segment.endIndex = i - 1;
                segment.startTime = flightData[phaseStart].timestamp;
                segment.endTime = flightData[i - 1].timestamp;
                segment.duration = segment.endTime - segment.startTime;
                phases.push_back(segment);
                
                // Start new phase
                currentPhase = detectedPhase;
                phaseStart = i;
            }
        }
        
        // Add final phase
        PhaseSegment segment;
        segment.phase = currentPhase;
        segment.startIndex = phaseStart;
        segment.endIndex = flightData.size() - 1;
        segment.startTime = flightData[phaseStart].timestamp;
        segment.endTime = flightData.back().timestamp;
        segment.duration = segment.endTime - segment.startTime;
        phases.push_back(segment);
        
        cout << "Detected " << phases.size() << " flight phases." << endl;
    }

    FlightPhase classifyPhase(size_t index) {
        const auto& point = flightData[index];
        
        // Ground: altitude < 50 ft, low speed
        if (point.altitude < 50 && point.groundspeed < 50) {
            return GROUND;
        }
        
        // Takeoff: low altitude, high climb rate, accelerating
        if (point.altitude < 1500 && point.verticalSpeed > 500) {
            return TAKEOFF;
        }
        
        // Climb: moderate/high altitude, positive climb rate
        if (point.altitude > 1500 && point.altitude < 30000 && 
            point.verticalSpeed > 300) {
            return CLIMB;
        }
        
        // Cruise: high altitude, low vertical speed
        if (point.altitude > 25000 && abs(point.verticalSpeed) < 500) {
            return CRUISE;
        }
        
        // Descent: moderate altitude, negative vertical speed
        if (point.altitude > 2000 && point.verticalSpeed < -300) {
            return DESCENT;
        }
        
        // Landing: low altitude, descending
        if (point.altitude < 2000 && point.altitude > 50 && 
            point.verticalSpeed < 0) {
            return LANDING;
        }
        
        return UNKNOWN;
    }

    void detectAnomalies() {
        cout << "Detecting anomalies..." << endl;
        
        for (size_t i = 1; i < flightData.size(); i++) {
            const auto& point = flightData[i];
            const auto& prev = flightData[i - 1];
            
            // Determine current flight phase for context-aware detection
            bool isLowAltitude = point.altitude < 1000;
            bool isHighAltitude = point.altitude > 10000;
            bool isDescending = point.verticalSpeed < -100;
            
            // ============ LANDING/IMPACT DETECTION ============
            
            // Hard Landing Detection (only check near ground)
            if (point.altitude < 100 && prev.altitude >= 100 && point.verticalSpeed < -600) {
                Anomaly anom;
                anom.type = "Hard Landing";
                anom.index = i;
                anom.timestamp = point.timestamp;
                anom.description = "Vertical speed at touchdown: " + 
                                to_string(point.verticalSpeed) + " fpm (threshold: -600 fpm)";
                anom.severity = (point.verticalSpeed < -1000) ? "CRITICAL" : "HIGH";
                anomalies.push_back(anom);
            }
            
            // Extreme Descent Rate (potential crash)
            if (point.verticalSpeed < -6000) {
                Anomaly anom;
                anom.type = "Extreme Descent Rate";
                anom.index = i;
                anom.timestamp = point.timestamp;
                anom.description = "Excessive vertical speed: " + to_string(point.verticalSpeed) + 
                                " fpm (critical threshold: -6000 fpm)";
                anom.severity = "CRITICAL";
                anomalies.push_back(anom);
            }
            
            // Rapid Deceleration at Low Altitude (impact signature)
            double speedChange = prev.airspeed - point.airspeed;
            if (point.altitude < 500 && speedChange > 50) {
                Anomaly anom;
                anom.type = "Rapid Deceleration at Low Altitude";
                anom.index = i;
                anom.timestamp = point.timestamp;
                anom.description = "Speed decreased by " + to_string(speedChange) + 
                                " kts in 1 second at " + to_string(point.altitude) + " ft altitude";
                anom.severity = "CRITICAL";
                anomalies.push_back(anom);
            }
            
            // High Speed at Low Altitude (terrain proximity warning)
            // Only flag when first entering dangerous zone
            if (point.altitude < 2000 && point.altitude > 100 && point.airspeed > 300 &&
                prev.altitude >= 2000) { // Only trigger when crossing threshold
                Anomaly anom;
                anom.type = "High Speed at Low Altitude - TERRAIN WARNING";
                anom.index = i;
                anom.timestamp = point.timestamp;
                anom.description = "Airspeed " + to_string(point.airspeed) + 
                                " kts at only " + to_string(point.altitude) + " ft AGL (GPWS ALERT)";
                anom.severity = "CRITICAL";
                anomalies.push_back(anom);
            }
            
            // Ground Impact Detection (final data point with abnormal conditions)
            if (i == flightData.size() - 1) {
                if (point.altitude < 50 && (prev.airspeed > 150 || point.airspeed > 150)) {
                    Anomaly anom;
                    anom.type = "GROUND IMPACT";
                    anom.index = i;
                    anom.timestamp = point.timestamp;
                    anom.description = "Flight ended with impact at " + 
                                    to_string(max(point.airspeed, prev.airspeed)) + " kts";
                    anom.severity = "CRITICAL";
                    anomalies.push_back(anom);
                }
            }
            
            // ============ SPEED ANOMALIES ============
            
            // Overspeed Detection (context-aware)
            if (!isLowAltitude && point.airspeed > 500) {
                Anomaly anom;
                anom.type = "Overspeed";
                anom.index = i;
                anom.timestamp = point.timestamp;
                anom.description = "Airspeed: " + to_string(point.airspeed) + " kts";
                anom.severity = "MEDIUM";
                anomalies.push_back(anom);
            }
            
            // Stall Warning - Only check at cruise altitude
            if (isHighAltitude && point.airspeed < 180) {
                Anomaly anom;
                anom.type = "Stall Warning";
                anom.index = i;
                anom.timestamp = point.timestamp;
                anom.description = "Low airspeed at cruise altitude: " + to_string(point.airspeed) + " kts";
                anom.severity = "CRITICAL";
                anomalies.push_back(anom);
            }
            
            // Sudden Speed Change
            double absSpeedChange = abs(point.airspeed - prev.airspeed);
            if (absSpeedChange > 100 && isHighAltitude) {
                Anomaly anom;
                anom.type = "Sudden Speed Change";
                anom.index = i;
                anom.timestamp = point.timestamp;
                anom.description = "Airspeed changed by " + to_string(absSpeedChange) + " kts in 1 second";
                anom.severity = "HIGH";
                anomalies.push_back(anom);
            }
            
            // ============ ALTITUDE ANOMALIES ============
            
            // Excessive Climb Rate
            if (point.verticalSpeed > 5000) {
                Anomaly anom;
                anom.type = "Excessive Climb Rate";
                anom.index = i;
                anom.timestamp = point.timestamp;
                anom.description = "Vertical speed: " + to_string(point.verticalSpeed) + " fpm";
                anom.severity = "MEDIUM";
                anomalies.push_back(anom);
            }
            
            // Excessive Descent Rate (only in cruise/high altitude)
            if (point.verticalSpeed < -4000 && isHighAltitude) {
                Anomaly anom;
                anom.type = "Excessive Descent Rate";
                anom.index = i;
                anom.timestamp = point.timestamp;
                anom.description = "Vertical speed: " + to_string(point.verticalSpeed) + " fpm at altitude";
                anom.severity = "HIGH";
                anomalies.push_back(anom);
            }
            
            // Rapid Altitude Change (potential data corruption or extreme turbulence)
            double altChange = abs(point.altitude - prev.altitude);
            if (altChange > 1000) {
                Anomaly anom;
                anom.type = "Rapid Altitude Change";
                anom.index = i;
                anom.timestamp = point.timestamp;
                anom.description = "Altitude changed by " + to_string(altChange) + " ft in 1 second";
                anom.severity = "CRITICAL";
                anomalies.push_back(anom);
            }
            
            // ============ AIRCRAFT ATTITUDE ANOMALIES ============
            
            // Excessive Bank Angle (only in cruise, not during turns)
            if (abs(point.roll) > 40 && isHighAltitude) {
                Anomaly anom;
                anom.type = "Excessive Bank Angle";
                anom.index = i;
                anom.timestamp = point.timestamp;
                anom.description = "Roll angle: " + to_string(point.roll) + "°";
                anom.severity = "MEDIUM";
                anomalies.push_back(anom);
            }
            
            // ============ ENGINE ANOMALIES ============
            
            // Engine Issue - Only flag if in cruise/climb and RPM drops suddenly
            if (isHighAltitude && !isDescending && point.engineRPM < 60) {
                Anomaly anom;
                anom.type = "Low Engine RPM in Cruise";
                anom.index = i;
                anom.timestamp = point.timestamp;
                anom.description = "Engine RPM: " + to_string(point.engineRPM) + "% at cruise altitude";
                anom.severity = "CRITICAL";
                anomalies.push_back(anom);
            }
        }
        
        cout << "Detected " << anomalies.size() << " anomalies." << endl;
    }

    void analyzeLanding(ofstream& report) {
        report << "LANDING ANALYSIS" << endl;
        report << "----------------------------------------" << endl;
        
        // Find landing phase
        PhaseSegment* landingPhase = nullptr;
        for (auto& phase : phases) {
            if (phase.phase == LANDING) {
                landingPhase = &phase;
                break;
            }
        }
        
        if (!landingPhase) {
            report << "No landing phase detected." << endl;
            return;
        }
        
        // Get touchdown point (altitude drops below 50 ft with low vertical speed change)
        int touchdownIndex = -1;
        for (int i = landingPhase->startIndex; i <= landingPhase->endIndex; i++) {
            if (flightData[i].altitude < 50 && i > 0) {
                touchdownIndex = i;
                break;
            }
        }
        
        // If not found in landing phase, check the last few points
        if (touchdownIndex == -1) {
            for (int i = flightData.size() - 1; i >= max(0, (int)flightData.size() - 200); i--) {
                if (flightData[i].altitude < 50 && flightData[i].groundspeed > 50) {
                    touchdownIndex = i;
                    break;
                }
            }
        }
        
        if (touchdownIndex == -1) {
            report << "Touchdown point not detected in data." << endl;
            return;
        }
        
        const auto& touchdown = flightData[touchdownIndex];
        
        report << "Touchdown Time: " << fixed << setprecision(2) 
            << (touchdown.timestamp / 60.0) << " minutes" << endl;
        report << "Touchdown Vertical Speed: " << touchdown.verticalSpeed << " fpm" << endl;
        report << "Touchdown Ground Speed: " << touchdown.groundspeed << " kts" << endl;
        report << "Touchdown Position: " << touchdown.latitude << "°N, " 
            << abs(touchdown.longitude) << "°W" << endl;
        
        // Landing quality assessment
        string landingQuality;
        if (touchdown.verticalSpeed > -200) {
            landingQuality = "Excellent (Soft Landing)";
        } else if (touchdown.verticalSpeed > -400) {
            landingQuality = "Good";
        } else if (touchdown.verticalSpeed > -600) {
            landingQuality = "Acceptable";
        } else if (touchdown.verticalSpeed > -800) {
            landingQuality = "Hard Landing";
        } else {
            landingQuality = "Very Hard Landing (Safety Concern)";
        }
        
        report << "Landing Quality: " << landingQuality << endl;
        report << endl;
    }

    string phaseToString(FlightPhase phase) {
        switch (phase) {
            case GROUND: return "Ground";
            case TAKEOFF: return "Takeoff";
            case CLIMB: return "Climb";
            case CRUISE: return "Cruise";
            case DESCENT: return "Descent";
            case LANDING: return "Landing";
            default: return "Unknown";
        }
    }

    double calculateTotalDistance() {
        double totalDistance = 0.0;
        for (size_t i = 1; i < flightData.size(); i++) {
            totalDistance += calculateGreatCircleDistance(
                flightData[i-1].latitude, flightData[i-1].longitude,
                flightData[i].latitude, flightData[i].longitude
            );
        }
        return totalDistance;
    }

    double calculateGreatCircleDistance(double lat1, double lon1, double lat2, double lon2) {
        const double EARTH_RADIUS_NM = 3440.065;
        lat1 *= M_PI / 180.0;
        lon1 *= M_PI / 180.0;
        lat2 *= M_PI / 180.0;
        lon2 *= M_PI / 180.0;
        
        double dlat = lat2 - lat1;
        double dlon = lon2 - lon1;
        
        double a = sin(dlat/2) * sin(dlat/2) + cos(lat1) * cos(lat2) * sin(dlon/2) * sin(dlon/2);
        double c = 2 * atan2(sqrt(a), sqrt(1-a));
        
        return EARTH_RADIUS_NM * c;
    }

    double getMaxAltitude() {
        double maxAlt = 0;
        for (const auto& point : flightData) {
            if (point.altitude > maxAlt) maxAlt = point.altitude;
        }
        return maxAlt;
    }

    double getMaxGroundSpeed() {
        double maxSpeed = 0;
        for (const auto& point : flightData) {
            if (point.groundspeed > maxSpeed) maxSpeed = point.groundspeed;
        }
        return maxSpeed;
    }

    double getAverageFuelFlow() {
        double total = 0;
        for (const auto& point : flightData) {
            total += point.fuelFlow;
        }
        return total / flightData.size();
    }

    double getTotalFuelUsed() {
        double totalFuel = 0;
        for (const auto& point : flightData) {
            // Fuel flow is in lbs/hr, timestep is 1 second
            totalFuel += (point.fuelFlow / 3600.0);
        }
        return totalFuel;
    }
};

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cerr << "Usage: " << argv[0] << " <input.csv> <output_report.txt>" << endl;
        return 1;
    }

    FlightAnalyzer analyzer;

    cout << "Loading flight data..." << endl;
    if (!analyzer.loadCSV(argv[1])) {
        return 1;
    }

    analyzer.analyze();
    analyzer.printSummary();
    analyzer.generateReport(argv[2]);
    analyzer.generateVisualizations(argv[1]);

    cout << "\nAnalysis complete!" << endl;

    return 0;
}