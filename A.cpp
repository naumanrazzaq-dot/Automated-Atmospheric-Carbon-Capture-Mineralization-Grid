#include <iostream>
#include <string>
#include <iomanip>
#include <exception>

using namespace std;

class PressureContainmentException : public exception {
private:
    string faultReason;

public:
    PressureContainmentException(string reason) : faultReason(reason) {}

    const char* what() const noexcept override {
        return faultReason.c_str();
    }
};

template <typename T>
class CycleBuffer {
private:
    T entries[3];
    int count;

public:
    CycleBuffer() : count(0) {}

    void insert(T val) {
        if (count < 3) {
            entries[count++] = val;
        }
    }

    T getMax() const {
        T maxVal = entries[0];
        for (int i = 1; i < count; i++) {
            if (entries[i] > maxVal) {
                maxVal = entries[i];
            }
        }
        return maxVal;
    }
};

class SequestrationInjectionHub {
private:
    string reservoirCode;
    double depthMeters;

public:
    SequestrationInjectionHub(string code, double depth) : reservoirCode(code), depthMeters(depth) {}

    void confirmBasaltLink() const {
        cout << "Connected to Basalt Injection Well [" << reservoirCode << "] at "
             << fixed << setprecision(0) << depthMeters << " m depth." << endl;
    }
};

class AmineScrubberTower {
private:
    double sorbentSaturationPct;

public:
    AmineScrubberTower(double saturation) : sorbentSaturationPct(saturation) {}

    void inspectSorbentBed() const {
        if (sorbentSaturationPct > 92.0) {
            throw PressureContainmentException("SORBENT SATURATION FAULT: Amine bed exceeded 92% capacity.");
        }
        cout << "Amine scrubber tower sorbent load at " << fixed << setprecision(1)
             << sorbentSaturationPct << "%." << endl;
    }
};

class CarbonCapturePlant {
protected:
    string facilityID;
    bool fansEngaged;

public:
    static int activeFacilities;

    CarbonCapturePlant(string id) : facilityID(id), fansEngaged(true) {
        activeFacilities++;
    }

    virtual ~CarbonCapturePlant() {
        activeFacilities--;
    }

    virtual void runCaptureSequence() = 0;

    friend ostream& operator<<(ostream& out, const CarbonCapturePlant& plant) {
        out << "[DAC Facility: " << plant.facilityID << " | Intake: " << (plant.fansEngaged ? "ACTIVE" : "SEALED") << "]";
        return out;
    }
};

int CarbonCapturePlant::activeFacilities = 0;

class AirContactorModule : virtual public CarbonCapturePlant {
protected:
    double airflowCubicMetersSec;

public:
    AirContactorModule(string id, double airflow) : CarbonCapturePlant(id), airflowCubicMetersSec(airflow) {}

    void verifyIntakeFans() {
        cout << "Air contactor [" << facilityID << "] intake velocity: " << airflowCubicMetersSec << " m3/s." << endl;
    }
};

class SupercriticalCompressorModule : virtual public CarbonCapturePlant {
protected:
    double pipelinePressureBar;

public:
    SupercriticalCompressorModule(string id, double pressure) : CarbonCapturePlant(id), pipelinePressureBar(pressure) {}

    void checkCompressionStage() {
        if (pipelinePressureBar > 140.0) {
            throw PressureContainmentException("OVERPRESSURE ALERT: Supercritical CO2 line exceeded 140 bar.");
        }
        cout << "Supercritical CO2 compressor [" << facilityID << "] locked at " << pipelinePressureBar << " bar." << endl;
    }
};

class DirectAirCaptureStation : public AirContactorModule, public SupercriticalCompressorModule {
private:
    AmineScrubberTower scrubber;
    SequestrationInjectionHub* basaltWell;
    CycleBuffer<double> captureRateLog;
    double annualCaptureTons;

public:
    DirectAirCaptureStation(string id, double airflow, double pressure, double saturation, SequestrationInjectionHub* well, double tonsPerYear)
        : CarbonCapturePlant(id),
          AirContactorModule(id, airflow),
          SupercriticalCompressorModule(id, pressure),
          scrubber(saturation),
          basaltWell(well),
          annualCaptureTons(tonsPerYear) {
        captureRateLog.insert(tonsPerYear - 1200.0);
        captureRateLog.insert(tonsPerYear);
        captureRateLog.insert(tonsPerYear - 450.0);
    }

    ~DirectAirCaptureStation() {
        cout << "Facility " << facilityID << " intake louvers closed and injection valves locked." << endl;
    }

    bool operator>(const DirectAirCaptureStation& other) const {
        return this->annualCaptureTons > other.annualCaptureTons;
    }

    void runCaptureSequence() override {
        cout << "\n--- Direct Air Capture Telemetry: " << *this << " ---" << endl;
        if (basaltWell != nullptr) {
            basaltWell->confirmBasaltLink();
        }
        scrubber.inspectSorbentBed();
        verifyIntakeFans();
        checkCompressionStage();
        cout << "Peak Annualized Capture Rate: " << fixed << setprecision(1) << captureRateLog.getMax() << " tons/yr" << endl;
    }
};

int main() {
    SequestrationInjectionHub nordicBasalt("WELL-HELLISHEIDI-04", 2200.0);

    DirectAirCaptureStation* dacAlpha = new DirectAirCaptureStation("DAC-ORCA-01", 1450.0, 112.5, 76.0, &nordicBasalt, 36000.0);
    DirectAirCaptureStation* dacBeta = new DirectAirCaptureStation("DAC-MAMMOTH-02", 1820.0, 152.0, 84.5, &nordicBasalt, 48000.0);

    CarbonCapturePlant* captureNetwork[2] = { dacAlpha, dacBeta };

    for (int i = 0; i < 2; i++) {
        try {
            captureNetwork[i]->runCaptureSequence();
        } catch (const PressureContainmentException& e) {
            cout << "EXCEPTION CAUGHT -> " << e.what() << endl;
        }
    }

    if (*dacBeta > *dacAlpha) {
        cout << "\nCapacity Benchmark: DAC-MAMMOTH-02 has higher rated annual CO2 sequestration." << endl;
    }

    cout << "\nActive Capture Facilities: " << CarbonCapturePlant::activeFacilities << endl;

    for (int i = 0; i < 2; i++) {
        delete captureNetwork[i];
    }

    cout << "Active Facilities After Shutdown: " << CarbonCapturePlant::activeFacilities << endl;

    return 0;
}
