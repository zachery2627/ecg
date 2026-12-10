#include "patient.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

using namespace std;

vector<Patient> load_patients(string file_name)
{
    ifstream file(file_name);

    if (!file.is_open())
    {
        throw runtime_error("could not open " + file_name);
    }

    vector<Patient> patients;
    string line;

    while (getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }

        stringstream s(line);
        Patient p;

        if (!(s >> p.id >> p.name >> p.birth
                >> p.sex >> p.noise))
        {
            throw runtime_error("invalid patient data");
        }

        if ((p.sex != 'M' && p.sex != 'F') ||
            p.noise <= 0)
        {
            throw runtime_error("invalid patient data");
        }

        int n = p.name.size();

        for (int i = 0; i < n; i++)
        {
            if (p.name[i] == '_')
            {
                p.name[i] = ' ';
            }
        }

        getline(s, p.note);

        if (!p.note.empty() && p.note[0] == ' ')
        {
            p.note.erase(0, 1);
        }

        patients.push_back(p);
    }

    if (patients.empty())
    {
        throw runtime_error("no patients found");
    }

    return patients;
}

int find_patient(vector<Patient> patients, string id)
{
    int n = patients.size();

    for (int i = 0; i < n; i++)
    {
        if (patients[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

