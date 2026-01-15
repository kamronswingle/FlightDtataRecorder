#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>
#include <string>
#include <cstdlib>

#include "json.hpp"

using json = nlohmann::json;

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

struct FlightPhase {
    string name;
    int duration;
    double targetAltitude;
    double targetAirspeed;
    double initialAirspeed;
    double finalAirspeed;
    double heading;
    double pitch;
    double roll;
    double engineRPM;
    double fuelFlow;
    
    // Optional parameters
    bool hasTurbulence;
    double turbulenceAmplitude;
    double turbulenceFrequency;
    
    // Ranges for gradual changes
    double engineRPMStart;
    double engineRPMEnd;
    double fuelFlowStart;
    double fuelFlowEnd;
};

class FlightDataGenerator {
public:
    FlightDataGenerator() : currentTime(0.0) {}

    bool loadFlightProfile(const string& jsonFile) {
        ifstream file(jsonFile);
        if (!file.is_open()) {
            cerr << "Error: Could not open flight profile: " << jsonFile << endl;
            return false;
        }

        json data;
        try {
            file >> data;
        } catch (json::parse_error& e) {
            cerr << "JSON parse error: " << e.what() << endl;
            return false;
        }

        // Load flight info
        flightName = data["flight_info"]["name"];
        startLat = data["initial_conditions"]["latitude"];
        startLon = data["initial_conditions"]["longitude"];

        for (const auto& phaseJson : data["phases"]) {
            FlightPhase phase;
            phase.name = phaseJson["name"];
            phase.duration = phaseJson["duration"];

            // Initialize defaults
            phase.targetAltitude = 0;
            phase.targetAirspeed = 0;
            phase.initialAirspeed = 0;
            phase.finalAirspeed = 0;
            phase.heading = 0;
            phase.pitch = 0;
            phase.roll = 0;
            phase.engineRPM = 0;
            phase.fuelFlow = 0;
            phase.hasTurbulence = false;
            phase.turbulenceAmplitude = 0;
            phase.turbulenceFrequency = 0;

            if (phaseJson.contains("target_altitude")) {
                phase.targetAltitude = phaseJson["target_altitude"];
            }
            if (phaseJson.contains("target_airspeed")) {
                phase.targetAirspeed = phaseJson["target_airspeed"];
            }
            if (phaseJson.contains("initial_airspeed")) {
                phase.initialAirspeed = phaseJson["initial_airspeed"];
            }
            if (phaseJson.contains("final_airspeed")) {
                phase.finalAirspeed = phaseJson["final_airspeed"];
            }
            if (phaseJson.contains("airspeed")) {
                phase.targetAirspeed = phaseJson["airspeed"];
                phase.initialAirspeed = phaseJson["airspeed"];
            }

            if (phaseJson.contains("heading")) {
                phase.heading = phaseJson["heading"];
            }
            if (phaseJson.contains("pitch")) {
                phase.pitch = phaseJson["pitch"];
            }
            if (phaseJson.contains("roll")) {
                phase.roll = phaseJson["roll"];
            }
            if (phaseJson.contains("engine_rpm")) {
                phase.engineRPM = phaseJson["engine_rpm"];
            }
            if (phaseJson.contains("fuel_flow")) {
                phase.fuelFlow = phaseJson["fuel_flow"];
            }

            // Turbulence
            if (phaseJson.contains("turbulence")) {
                auto turb = phaseJson["turbulence"];
                if (turb.contains("enabled")) {
                    phase.hasTurbulence = turb["enabled"];
                }
                if (turb.contains("altitude_variation")) {
                    phase.turbulenceAmplitude = turb["altitude_variation"];
                }
                if (turb.contains("frequency")) {
                    phase.turbulenceFrequency = turb["frequency"];
                }
            }

            // RPM/Fuel ranges - FIXED
            if (phaseJson.contains("engine_rpm_range") && phaseJson["engine_rpm_range"].is_array()) {
                auto rpm_array = phaseJson["engine_rpm_range"];
                if (rpm_array.size() >= 2) {
                    phase.engineRPMStart = rpm_array[0];
                    phase.engineRPMEnd = rpm_array[1];
                }
            } else {
                phase.engineRPMStart = phase.engineRPM;
                phase.engineRPMEnd = phase.engineRPM;
            }
            
            if (phaseJson.contains("fuel_flow_range") && phaseJson["fuel_flow_range"].is_array()) {
                auto fuel_array = phaseJson["fuel_flow_range"];
                if (fuel_array.size() >= 2) {
                    phase.fuelFlowStart = fuel_array[0];
                    phase.fuelFlowEnd = fuel_array[1];
                }
            } else {
                phase.fuelFlowStart = phase.fuelFlow;
                phase.fuelFlowEnd = phase.fuelFlow;
            }
            
            phases.push_back(phase);
        }

        cout << "Loaded flight profile: " << flightName << endl;
        cout << "Phases: " << phases.size() << endl;
        return true;
    }

    void generateFlight() {
        FlightDataPoint initialPoint;
        initialPoint.timestamp = 0;
        initialPoint.latitude = startLat;
        initialPoint.longitude = startLon;
        initialPoint.altitude = 0;
        initialPoint.airspeed = 0;
        initialPoint.groundspeed = 0;
        initialPoint.heading = 360;
        initialPoint.pitch = 0;
        initialPoint.roll = 0;
        initialPoint.verticalSpeed = 0;
        initialPoint.engineRPM = 0;
        initialPoint.fuelFlow = 0;
        
        flightData.push_back(initialPoint);
        currentTime = 1.0;

        for (const auto& phase : phases) {
            generatePhase(phase);
        }
    }

    void exportToCSV(const string& fileName) {
        ofstream file(fileName);

        if (!file.is_open()) {
            cerr << "Error Opening Output File!" << endl;
            return;
        }

        file << "timestamp,latitude,longitude,altitude,airspeed,groundspeed," 
            << "heading,pitch,roll,vertical_speed,engine_RPM,fuel_flow\n";

        for (const auto& point : flightData) {
            file << point.timestamp << ","
            << point.latitude << ","
            << point.longitude << ","
            << point.altitude << ","
            << point.airspeed << ","
            << point.groundspeed << ","
            << point.heading << ","
            << point.pitch << ","
            << point.roll << ","
            << point.verticalSpeed << ","
            << point.engineRPM << ","
            << point.fuelFlow << "\n";
        }

        file.close();
        cout << "Flight Data Exported to " << fileName << endl;
        cout << "Total Data Points: " << flightData.size() << endl;
    }

    void printFlightMetrics() {
        cout << endl << "========Flight Summary========" << endl;
        cout << "Flight: " << flightName << endl;
        cout << "Total Duration: " << currentTime << " seconds (" 
             << (currentTime / 60.0) << " minutes)" << endl;
        cout << "Max Altitude: " << getMaxAltitude() << " ft" << endl;
        cout << "Total Distance: ~" << calculateDistance() << " nm" << endl;
        cout << "Average Ground Speed: " << getAverageGroundSpeed() << " kts" << endl;
        
        cout << "Start Position: " << flightData.front().latitude << "N, " << abs(flightData.front().longitude) << "W" << endl;
        cout << "End Position: " << flightData.back().latitude << "N, " << abs(flightData.back().longitude) << "W" << endl;
    }

private:
    vector<FlightDataPoint> flightData;
    double currentTime;

    string flightName;
    double startLat;
    double startLon;
    vector<FlightPhase> phases;

    void updatePosition(FlightDataPoint& point, const FlightDataPoint& previous, 
                       double heading, double groundspeed) {
        double distance_nm = groundspeed / 3600.0;
        double heading_rad = heading * M_PI / 180.0;
        
        double dlat = (distance_nm / 60.0) * cos(heading_rad);
        double dlon = (distance_nm / (60.0 * cos(previous.latitude * M_PI / 180.0))) * sin(heading_rad);
        
        point.latitude = previous.latitude + dlat;
        point.longitude = previous.longitude + dlon;
    }

    void generatePhase(const FlightPhase& phase) {
        double startAltitude = flightData.back().altitude;
        double startAirspeed = flightData.back().airspeed;
        
        for (int i = 1; i <= phase.duration; i++) {
            FlightDataPoint point;
            point.timestamp = currentTime;
            
            double progress = i / (double)phase.duration;
            
            // Altitude
            if (phase.hasTurbulence) {
                point.altitude = phase.targetAltitude + 
                                phase.turbulenceAmplitude * sin(i * phase.turbulenceFrequency);
            } else {
                point.altitude = startAltitude + (phase.targetAltitude - startAltitude) * progress;
            }
            
            // Airspeed
            if (phase.finalAirspeed > 0) {
                point.airspeed = phase.initialAirspeed + 
                                (phase.finalAirspeed - phase.initialAirspeed) * progress;
            } else {
                point.airspeed = startAirspeed + (phase.targetAirspeed - startAirspeed) * progress;
            }
            
            // Groundspeed (simple model: airspeed +/- wind)
            point.groundspeed = max(0.0, point.airspeed + (phase.name == "cruise" ? 20.0 : -10.0));
            
            // Attitude
            point.heading = phase.heading;
            point.pitch = phase.pitch;
            point.roll = phase.roll;
            
            // Position
            updatePosition(point, flightData.back(), point.heading, point.groundspeed);
            
            // Vertical speed
            point.verticalSpeed = (point.altitude - flightData.back().altitude) * 60.0;
            
            // Engine parameters
            point.engineRPM = phase.engineRPMStart + 
                             (phase.engineRPMEnd - phase.engineRPMStart) * progress;
            point.fuelFlow = phase.fuelFlowStart + 
                            (phase.fuelFlowEnd - phase.fuelFlowStart) * progress;
            
            flightData.push_back(point);
            currentTime += 1.0;
        }
    }

    double getMaxAltitude() {
        double max = flightData.front().altitude;
        for (const auto& point : flightData) {
            if (max < point.altitude) max = point.altitude;
        }
        return max;
    }

    double getAverageGroundSpeed() {
        double total = 0.0;
        for (const auto& point : flightData) {
            total += point.groundspeed;
        }
        return total / flightData.size();
    }

    double calculateDistance() {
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
        const double EARTH_RADIUS_NAUT_M = 3440.065;
        lat1 *= M_PI / 180.0;
        lon1 *= M_PI / 180.0;
        lat2 *= M_PI / 180.0;
        lon2 *= M_PI / 180.0;
        
        double dlat = lat2 - lat1;
        double dlon = lon2 - lon1;
        
        double a = sin(dlat/2) * sin(dlat/2) + cos(lat1) * cos(lat2) * sin(dlon/2) * sin(dlon/2);
        double c = 2 * atan2(sqrt(a), sqrt(1-a));
        
        return EARTH_RADIUS_NAUT_M * c;
    }
};

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cerr << "Usage: " << argv[0] << " <flight_profile.json> <output.csv>" << endl;
        return 1;
    }

    FlightDataGenerator generator;

    if (!generator.loadFlightProfile(argv[1])) {
        return 1;
    }

    cout << "Generating Flight Data..." << endl;
    generator.generateFlight();

    cout << "Exporting To CSV..." << endl;
    generator.exportToCSV(argv[2]);

    generator.printFlightMetrics();

    return 0;
}