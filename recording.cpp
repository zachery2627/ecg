#include "recording.h"

#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

using namespace std;

double Recording::peak()
{
    double answer = data[0];
    int n = data.size();

    for (int i = 1; i < n; i++)
    {
        if (data[i] > answer)
        {
            answer = data[i];
        }
    }

    return answer;
}

double Recording::mean()
{
    double sum = 0.0;
    int n = data.size();

    for (int i = 0; i < n; i++)
    {
        sum = sum + data[i];
    }

    return sum / n;
}

vector<Recording> load_recordings(string file_name)
{
    ifstream file(file_name);

    if (!file.is_open())
    {
        throw runtime_error("could not open " + file_name);
    }

    vector<Recording> recordings;
    string line;

    while (getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }

        stringstream s(line);
        Recording r;

        if (!(s >> r.id >> r.lead >> r.rate))
        {
            throw runtime_error("invalid recording data");
        }

        if ((r.lead != 1 && r.lead != 2) ||
            r.rate <= 0)
        {
            throw runtime_error("invalid recording data");
        }

        double v;

        while (s >> v)
        {
            r.data.push_back(v);
        }

        if (r.data.empty())
        {
            throw runtime_error("no samples found");
        }

        recordings.push_back(r);
    }

    if (recordings.empty())
    {
        throw runtime_error("no recordings found");
    }

    return recordings;
}

void check_recordings(
    vector<Recording> recordings,
    vector<Patient> patients
)
{
    int n = recordings.size();

    for (int i = 0; i < n; i++)
    {
        string id = recordings[i].id;

        if (find_patient(patients, id) == -1)
        {
            throw runtime_error(
                "patient " + id + " not found"
            );
        }

        int lead1 = 0;
        int lead2 = 0;
        int a = -1;
        int b = -1;

        for (int j = 0; j < n; j++)
        {
            if (recordings[j].id == id)
            {
                if (recordings[j].lead == 1)
                {
                    lead1++;
                    a = j;
                }
                else if (recordings[j].lead == 2)
                {
                    lead2++;
                    b = j;
                }
            }
        }

        if (lead1 != 1 || lead2 != 1)
        {
            throw runtime_error(
                "missing or duplicate lead for " + id
            );
        }

        if (recordings[a].rate != recordings[b].rate)
        {
            throw runtime_error(
                "sampling rates do not match for " + id
            );
        }

        if (recordings[a].data.size() !=
            recordings[b].data.size())
        {
            throw runtime_error(
                "sample counts do not match for " + id
            );
        }
    }
}

void write_report(
    string file_name,
    vector<Recording> recordings,
    vector<Patient> patients
)
{
    ofstream file(file_name);

    if (!file.is_open())
    {
        throw runtime_error("could not open " + file_name);
    }

    int n = recordings.size();

    for (int i = 0; i < n; i++)
    {
        int used = 0;

        for (int j = 0; j < i; j++)
        {
            if (recordings[j].id == recordings[i].id)
            {
                used = 1;
            }
        }

        if (used == 1)
        {
            continue;
        }

        string id = recordings[i].id;
        int p = find_patient(patients, id);
        int a = -1;
        int b = -1;

        for (int j = 0; j < n; j++)
        {
            if (recordings[j].id == id &&
                recordings[j].lead == 1)
            {
                a = j;
            }

            if (recordings[j].id == id &&
                recordings[j].lead == 2)
            {
                b = j;
            }
        }

        int samples = recordings[a].data.size();
        int rate = recordings[a].rate;
        double duration = 1.0 * samples / rate;

        file << "Patient " << patients[p].name
             << " (ID: " << patients[p].id << ") "
             << patients[p].sex << " "
             << patients[p].birth << ": "
             << patients[p].note << "\n";

        file << fixed << setprecision(3)
             << "Noise threshold: "
             << patients[p].noise << "\n";

        file << samples
             << " samples, sampling rate: "
             << rate
             << " Hz, duration of recording: "
             << defaultfloat << setprecision(6)
             << duration << " seconds\n\n";

        int pos[2] = {a, b};

        for (int j = 0; j < 2; j++)
        {
            double peak = recordings[pos[j]].peak();
            double mean = recordings[pos[j]].mean();
            double snr = peak / patients[p].noise;

            file << fixed << setprecision(3)
                 << "- lead "
                 << recordings[pos[j]].lead
                 << ": peak voltage = " << peak
                 << ", mean voltage = " << mean
                 << ", SNR = "
                 << setprecision(2) << snr;

            if (snr > 5)
            {
                file << " [OK]\n";
            }
            else
            {
                file << " [WARNING: low amplitude]\n";
            }
        }

        file << "\n"
             << "----------------------------------------"
             << "--------------------------------\n";
    }
}