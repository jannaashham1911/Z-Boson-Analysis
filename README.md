# Z-Boson Analysis Project ⚛️

## Overview
This project analyzes real collision data from the CMS experiment at CERN to reconstruct the invariant mass of the Z boson. It identifies the $Z \rightarrow \mu^+ \mu^-$ decay channel.

## Structure
* `analyzer.cpp`: The C++ core that reads the raw CSV data, filters for valid muon pairs, and calculates the invariant mass.
* `plotter.py`: A Python script that visualizes the results.
* `mass_results.txt`: The processed data output.

## Results
The analysis processed 100,000 events and successfully isolated the Z boson peak at approximately 91.2 GeV.

![Z Boson Peak](z_boson_peak.png)