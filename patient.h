
#ifndef PATIENT_H
#define PATIENT_H

#include <string>
#include <vector>

class Patient
{
public:
    std::string id;
    std::string name;
    std::string birth;
    char sex;
    double noise;
    std::string note;
};

std::vector<Patient> load_patients(std::string file_name);

int find_patient(
    std::vector<Patient> patients,
    std::string id
);
#endif
