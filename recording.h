#ifndef RECORDING_H
#define RECORDING_H

#include "patient.h"

#include <string>
#include <vector>
class recording
{
    public:
    std::string id;
    int lead;
    int rate;
    std::vector<double> data
}
class Recording
{
public:
    std::string id;
    int lead;
    int rate;
    std::vector<double> data;

    double peak();
    double mean();
};

std::vector<Recording> load_recordings(
    std::string file_name
);

void check_recordings(
    std::vector<Recording> recordings,
    std::vector<Patient> patients
);

void write_report(
    std::string file_name,
    std::vector<Recording> recordings,
    std::vector<Patient> patients
);

#endif