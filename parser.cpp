#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>
#include <iomanip>
#include <limits>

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
    
    bool isValid;  // Flag for data validation
};

struct ValidationLimits {
    double minAltitude = -1000;      // ft (Death Valley)
    double maxAltitude = 60000;      // ft (max commercial)
    double minAirspeed = 0;          // kts
    double maxAirspeed = 600;        // kts
    double minGroundspeed = 0;       // kts
    double maxGroundspeed = 700;     // kts
    double minHeading = 0;           // degrees
    double maxHeading = 360;         // degrees
    double minPitch = -90;           // degrees
    double maxPitch = 90;            // degrees
    double minRoll = -180;           // degrees
    double maxRoll = 180;            // degrees
    double minVerticalSpeed = -6000; // fpm (max descent)
    double maxVerticalSpeed = 6000;  // fpm (max climb)
    double minEngineRPM = 0;         // %
    double maxEngineRPM = 110;       // %
    double minFuelFlow = 0;          // lbs/hr
    double maxFuelFlow = 15000;      // lbs/hr
};

class FlightDataParser {
private:
    vector<FlightDataPoint> flightData;
    ValidationLimits limits;
    
    int totalRecords;
    int validRecords;
    int invalidRecords;
    int corruptedRecords;
    
    vector<string> errors;

public:
    FlightDataParser() : totalRecords(0), validRecords(0), 
                         invalidRecords(0), corruptedRecords(0) {}

    bool parseCSV(const string& filename) {
        ifstream file(filename);
        
        if (!file.is_open()) {
            cerr << "Error: Could not open file " << filename << endl;
            return false;
        }

        string line;
        int lineNumber = 0;
        
        // Read header
        if (getline(file, line)) {
            lineNumber++;
            cout << "CSV Header: " << line << endl;
        }

        // Read data
        while (getline(file, line)) {
            lineNumber++;
            totalRecords++;
            
            FlightDataPoint point = parseLine(line, lineNumber);
            
            if (point.isValid) {
                validRecords++;
            } else {
                invalidRecords++;
            }
            
            flightData.push_back(point);
        }

        file.close();
        
        cout << "\n=== Parsing Complete ===" << endl;
        cout << "Total records: " << totalRecords << endl;
        cout << "Valid records: " << validRecords << endl;
        cout << "Invalid records: " << invalidRecords << endl;
        cout << "Corrupted records: " << corruptedRecords << endl;
        
        return true;
    }

    void printStatistics() {
        if (flightData.empty()) {
            cout << "No data to analyze." << endl;
            return;
        }

        cout << "\n=== Flight Data Statistics ===" << endl;
        
        // Calculate statistics
        double minAlt = numeric_limits<double>::max();
        double maxAlt = numeric_limits<double>::lowest();
        double avgAlt = 0;
        
        double minSpeed = numeric_limits<double>::max();
        double maxSpeed = numeric_limits<double>::lowest();
        double avgSpeed = 0;
        
        double minVSpeed = numeric_limits<double>::max();
        double maxVSpeed = numeric_limits<double>::lowest();
        
        int validCount = 0;
        
        for (const auto& point : flightData) {
            if (!point.isValid) continue;
            
            validCount++;
            
            // Altitude
            if (point.altitude < minAlt) minAlt = point.altitude;
            if (point.altitude > maxAlt) maxAlt = point.altitude;
            avgAlt += point.altitude;
            
            // Speed
            if (point.groundspeed < minSpeed) minSpeed = point.groundspeed;
            if (point.groundspeed > maxSpeed) maxSpeed = point.groundspeed;
            avgSpeed += point.groundspeed;
            
            // Vertical speed
            if (point.verticalSpeed < minVSpeed) minVSpeed = point.verticalSpeed;
            if (point.verticalSpeed > maxVSpeed) maxVSpeed = point.verticalSpeed;
        }
        
        avgAlt /= validCount;
        avgSpeed /= validCount;
        
        double duration = flightData.back().timestamp;
        
        cout << fixed << setprecision(2);
        cout << "Flight Duration: " << duration << " seconds (" 
             << (duration / 60.0) << " minutes)" << endl;
        
        cout << "\nAltitude:" << endl;
        cout << "  Min: " << minAlt << " ft" << endl;
        cout << "  Max: " << maxAlt << " ft" << endl;
        cout << "  Avg: " << avgAlt << " ft" << endl;
        
        cout << "\nGround Speed:" << endl;
        cout << "  Min: " << minSpeed << " kts" << endl;
        cout << "  Max: " << maxSpeed << " kts" << endl;
        cout << "  Avg: " << avgSpeed << " kts" << endl;
        
        cout << "\nVertical Speed:" << endl;
        cout << "  Max Climb: " << maxVSpeed << " fpm" << endl;
        cout << "  Max Descent: " << minVSpeed << " fpm" << endl;
        
        cout << "\nPosition:" << endl;
        cout << "  Start: " << flightData.front().latitude << "N, " 
             << abs(flightData.front().longitude) << "W" << endl;
        cout << "  End: " << flightData.back().latitude << "N, " 
             << abs(flightData.back().longitude) << "W" << endl;
    }

    void printErrors() {
        if (errors.empty()) {
            cout << "\nNo errors found!" << endl;
            return;
        }

        cout << "\n=== Validation Errors ===" << endl;
        size_t maxDisplay = 20;
        size_t count = 0;
        
        for (const auto& error : errors) {
            cout << error << endl;
            count++;
            if (count >= maxDisplay && errors.size() > maxDisplay) {
                cout << "... and " << (errors.size() - maxDisplay) 
                     << " more errors" << endl;
                break;
            }
        }
    }

    vector<FlightDataPoint>& getData() {
        return flightData;
    }

private:
    FlightDataPoint parseLine(const string& line, int lineNumber) {
        FlightDataPoint point;
        point.isValid = true;
        
        stringstream ss(line);
        string token;
        vector<string> tokens;
        
        // Split by comma
        while (getline(ss, token, ',')) {
            tokens.push_back(token);
        }
        
        // Check if we have the right number of fields
        if (tokens.size() != 12) {
            point.isValid = false;
            corruptedRecords++;
            errors.push_back("Line " + to_string(lineNumber) + 
                           ": Expected 12 fields, got " + to_string(tokens.size()));
            return point;
        }
        
        // Parse each field
        try {
            point.timestamp = stod(tokens[0]);
            point.latitude = stod(tokens[1]);
            point.longitude = stod(tokens[2]);
            point.altitude = stod(tokens[3]);
            point.airspeed = stod(tokens[4]);
            point.groundspeed = stod(tokens[5]);
            point.heading = stod(tokens[6]);
            point.pitch = stod(tokens[7]);
            point.roll = stod(tokens[8]);
            point.verticalSpeed = stod(tokens[9]);
            point.engineRPM = stod(tokens[10]);
            point.fuelFlow = stod(tokens[11]);
        } catch (const invalid_argument& e) {
            point.isValid = false;
            corruptedRecords++;
            errors.push_back("Line " + to_string(lineNumber) + 
                           ": Invalid numeric value");
            return point;
        } catch (const out_of_range& e) {
            point.isValid = false;
            corruptedRecords++;
            errors.push_back("Line " + to_string(lineNumber) + 
                           ": Value out of range");
            return point;
        }
        
        // Validate ranges
        validatePoint(point, lineNumber);
        
        return point;
    }

    void validatePoint(FlightDataPoint& point, int lineNumber) {
        bool hasError = false;
        string errorMsg = "Line " + to_string(lineNumber) + ": ";
        
        if (point.altitude < limits.minAltitude || point.altitude > limits.maxAltitude) {
            errorMsg += "Altitude out of range (" + to_string(point.altitude) + " ft); ";
            hasError = true;
        }
        
        if (point.airspeed < limits.minAirspeed || point.airspeed > limits.maxAirspeed) {
            errorMsg += "Airspeed out of range (" + to_string(point.airspeed) + " kts); ";
            hasError = true;
        }
        
        if (point.groundspeed < limits.minGroundspeed || point.groundspeed > limits.maxGroundspeed) {
            errorMsg += "Groundspeed out of range (" + to_string(point.groundspeed) + " kts); ";
            hasError = true;
        }
        
        if (point.heading < limits.minHeading || point.heading > limits.maxHeading) {
            errorMsg += "Heading out of range (" + to_string(point.heading) + "); ";
            hasError = true;
        }
        
        if (point.pitch < limits.minPitch || point.pitch > limits.maxPitch) {
            errorMsg += "Pitch out of range (" + to_string(point.pitch) + "); ";
            hasError = true;
        }
        
        if (point.verticalSpeed < limits.minVerticalSpeed || 
            point.verticalSpeed > limits.maxVerticalSpeed) {
            errorMsg += "Vertical speed out of range (" + to_string(point.verticalSpeed) + " fpm); ";
            hasError = true;
        }
        
        if (point.engineRPM < limits.minEngineRPM || point.engineRPM > limits.maxEngineRPM) {
            errorMsg += "Engine RPM out of range (" + to_string(point.engineRPM) + "%); ";
            hasError = true;
        }
        
        if (hasError) {
            point.isValid = false;
            errors.push_back(errorMsg);
        }
    }
};

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cerr << "Usage: " << argv[0] << " <flight_data.csv>" << endl;
        return 1;
    }

    FlightDataParser parser;

    cout << "Parsing flight data from: " << argv[1] << endl;
    
    if (!parser.parseCSV(argv[1])) {
        return 1;
    }

    parser.printStatistics();
    parser.printErrors();

    return 0;
}