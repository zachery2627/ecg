[README (3)(1).md](https://github.com/user-attachments/files/36187945/README.3.1.md)
# ecg[![Open in GitHub Codespaces](https://github.com/codespaces/badge.svg)](https://codespaces.new/jdtournier/cpp_cw2_resit/tree/main?quickstart=1)


# BEng Biomedical Engineering
### Object-Oriented Programming (5CCYB041) &ndash; Assessment 2


## Objective

To demonstrate proficiency in C++ by developing a program to perform a defined computational task.


# Assessment criteria

Your submission will be marked according to the following criteria:

**40%: Performance**
- Does the program compile?
- Does the program run successfully?
- Is the output correct?
- Does the program meet all requirements?
- Is the code for each individual aspect of the task correct?
- Are command-line arguments handled correctly?

**30%: Design**
- Is the code logically organised?
- Does it use appropriate C++ features?
- Does it make good use of control and data structures?
- Does it make good use of functions?
- Does it make good use of classes?
- Does the code include error checking and appropriate handling?
- Does it make good use of more advanced C++ features such as template programming or operator overloading, where appropriate?

**30%: Maintainability**
- Is the code easily understandable?
- Is the code designed for modularity and re-use?
- Is the code organised across multiple files?
- Are classes, functions and variables given interpretable names?
- Does the code follow established naming conventions?
- Does the code include comments where appropriate?
- Is code indentation correct throughout?




---

# Introduction

In modern cardiology and clinical engineering, electrocardiograms (ECGs) are fundamental non-invasive diagnostic tools used to record the electrical activity of the myocardium. A standard ECG session captures voltage changes across time using multiple channels called leads. Each lead provides a unique perspective of the electrical depolarization and repolarization waves moving through the heart.

In real-world clinical software, patient telemetry and diagnostic measurements rarely originate from a single source:
- Administrative & session information contains demographic data (age, sex, etc) alongside baseline session parameters recorded by the technician at the start of the examination.
- Signal telemetry contains high-frequency time-series voltage data recorded continuously by the physical acquisition hardware.

Because these data streams are exported separately by hospital telemetry systems, biomedical software must be able to load both formats, validate their integrity, and match each lead recording with the corresponding patient before performing automated signal analysis.


Biological signals recorded from human skin are inherently noisy. During any given recording session, a patient's baseline noise floor can vary due to physiological factors (e.g. skin-electrode impedance, subcutaneous fat thickness) and environmental factors (e.g. interference from nearby equipment or motion artefacts). Clinical monitors therefore assess the baseline noise signal for each patient before each recording, which can be used to avoid false alarms on noisy signals or miss low-voltage cardiac events.

# Instructions

Your task in this assignment is to write a C++ program to process clinical ECG data, and provide a audit report providing an overview of the data for each patient in the database. 

Your program should perform the following main steps:
1. Load the patient clinical information.
2. Load the multi-lead ECG recordings for which a report is required.
3. Match each ECG traces with the corresponding patient record.
4. Compute key diagnostic signal metrics:
   - peak voltage
   - mean voltage
   - signal duration
   - signal-to-noise
   - an indication of whether the SNR is greater than 5, which is deemed sufficient for further processing. 
5. Output a cleanly formatted clinical audit report to an output text file (specified as a command-line argument). 

# Program requirements

> [!IMPORTANT]
>
> It is not sufficient for your submission simply to address the requirements outlined below: you will be assessed primarily on the *quality* of the code produced.
>
> Extra credit will be given to solutions that make judicious and appropriate use of advanced C++ features to avoid code duplication, promote code re-use, enhance readability, reduce the maintenance burden, and improve the usability of the program from the user's perspective. This includes notably: error handling and reporting, functions and classes, operator overloading and template programming.

## Command-line interface 

Your program should accept at least 3 arguments: the filename of the file containing the patient clinical database, the filename of the file containing the ECG recordings, and the filename to use for the output report.

## Loading the input data 
 
 You are provided with a number of data files in the `data` folder:
- `data/patient_database.txt`: patient clinical information database
- `data/ecg_recordings/YYYY_MM_DD.txt`: ECG recordings obtained on different days, according to the date specified in the filename.

### Patient information database

The patient clinical information database consists of a text file, with each line corresponding to a different patient. For each line:
1. The first entry is the unique ID of the patient.
2. The second entry is the full name of the patient, in the format `Lastname_Firstname` (any space is replaced by an underscore).
3. The third entry is the patient's date of birth, in the format `DD-MM-YYYY`.
4. The fourth entry is the sex of the patient, coded as a single character: `M` or `F`.
5. The fifth entry is the baseline noise threshold for this patient (in $mV$).
6. Any further entries in the line can be used to store additional comments.

This is illustrated below:

```
A104829 Smith_John 14-03-1958 M 0.15 Suspected Atrial Fibrillation
A839201 Davis_Alice 22-09-1971 F 0.10 Routine Hypertension Screening
A492018 Patel_Rajesh 05-11-1952 M 0.20 Unexplained Syncope
…
```

### ECG recording files

You are also provided with a number of ECG recordings files, stored within the `data/ecg_recordings` folder, and labelled according to the day the data were acquired. Each file consists of a text file, with each line corresponding to the measurements for a specific lead (in $mV$). 


 The data in each ECG recording file is formatted as illustrated below:
```
A830291 1 250 0.002 0.0 0.001 -0.005 -0.005  … 
A830291 2 250 -0.001 0.002 0.0 -0.015 -0.005 …
A903821 1 250 -0.015 -0.023 -0.01 0.044 0.065 …
…
```


In more detail, each line corresponds to a distinct ECG lead recording, and consists of:
1. The patient ID, which should match one of the patients in the patient clinical information database.
2. The lead ID, consisting of a single integer number (1 or 2). 
3. The sampling rate in $Hz$
4. The measured ECG samples (in $mV$), in the order of acquisition. Note that the number of samples is large and can differ between recordings.

Each recording within a recording file can have different numbers of samples and different sampling rates, but to be valid:
- There should be exactly one recording for each of the two leads for each patient (in other words, there should be no duplicate or missing lead recordings).
- The sampling rates should match between the two leads for each patient.
- The number of samples should match between the two leads for each patient.

Your program should not process invalid ECG recording files, and instead raise an error on the terminal.

Your program should be capable of loading any file provided in this format, regardless of the number of data rows, or the number of ECG samples in each row. 

Note that the recording file will only contain recordings for a small number of patients. However, every patient ID listed in the recording file should be present in the patient database. It is an error for a recording file to contain recordings for patients whose ID is not found in the patient database.

## Compute the signal metrics 

For each ECG recording, compute the following metrics: 

### The sample duration:

$$ T = N / f_s $$

where $N$ in the number of samples, and $f_s$ is the sampling frequency.

### The peak signal

$$ s_\textrm{peak} = \max_i \{ s_i \} $$

where $\{ s_i \}$ is the set of samples acquired as part of that ECG recording.
 
### The mean signal

$$ \bar{s} = \frac{1}{N} \sum_i s_i$$

### The signal to noise ratio (SNR)

$$ SNR = s_\textrm{peak} / s_\textrm{threshold} $$

where $s_\textrm{threshold}$ is the baseline noise threshold as recorded for that patient in the patient database.

## Writing the result to file

Your program should write its final report to the text file specified as the final command-line argument. This should include, for each valid recording found in the ECG recording file:
- The name, ID, sex and date of birth of the matching patient.
- The baseline noise threshold for that patient.
- The number of samples, sampling frequency, and total duration for that ECG recording.
- For each ECG lead:
  - the peak and mean voltage
  - the SNR
  - an indication of whether the recording has sufficient SNR (SNR > 5)

Part of an example report is shown below:
```
Patient Taylor Emma (ID: A582910) F 12-12-1990:  Palpitations and Anxiety
Noise threshold: 0.080
1298 samples, sampling rate: 100 Hz, duration of recording: 12.98 seconds
 - lead 1: peak voltage = 0.965, mean voltage = 0.036, SNR = 12.06 [OK]
 - lead 2: peak voltage = 1.201, mean voltage = 0.044, SNR = 15.01 [OK]
------------------------------------------------------------------------
Patient Clark Matthew (ID: A384920) M 02-02-1950:  Chronic Heart Failure Assessment
Noise threshold: 0.240
3281 samples, sampling rate: 200 Hz, duration of recording: 16.405 seconds
 - lead 1: peak voltage = 1.078, mean voltage = 0.043, SNR = 4.49 [WARNING: low amplitude]
 - lead 2: peak voltage = 1.347, mean voltage = 0.054, SNR = 5.61 [OK]
------------------------------------------------------------------------
```

