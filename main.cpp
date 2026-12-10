#include "patient.h"
#include "recording.h"

#include <exception>
#include <iostream>

using namespace std;

int main(int argc, char *argv[])
{
    if (argc != 4)
    {
        cerr << "ERROR: invalid number of arguments.\n\n";
        cerr << "Command usage:\n\n";
        cerr << "  ecg_report patients.txt"
             << " recordings.txt report.txt\n\n";

        return 1;
    }

    try
    {
        vector<Patient> patients =
            load_patients(argv[1]);

        vector<Recording> recordings =
            load_recordings(argv[2]);

        check_recordings(recordings, patients);

        write_report(
            argv[3],
            recordings,
            patients
        );
    }
    catch (exception &e)
    {
        cerr << "ERROR: "
             << e.what()
             << " - aborting\n";

        return 1;
    }

    return 0;
}