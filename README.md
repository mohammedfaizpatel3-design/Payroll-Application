# Payroll file system.

A command-line C++ application that calculates taxi driver pay from monthly mileage files. Originally written as university coursework and improved since submission.

# Features
- Reads driver rates and monthly mileage files, and calculates pay before and after tax
- Writes the results to an output file for each month (for example `jan26_output.txt`)
- Logs invalid or missing data to `errors.txt`
- Searches drivers by ID or name (not case sensitive)
- Sorts drivers by rate, miles driven or pay
- Processes a new payroll file entered by the user (menu option 2)

# How to run
Open the project in Xcode and press Cmd+R, or compile from the terminal:

    g++ main.cpp -o payroll
    ./payroll

The data files (`drivers.txt`, `jan26.txt` and so on) must be in the folder the program runs from. If you see "file could not be opened", this is usually why.

# File data formats
- `drivers.txt`: one driver per line as `ID Name RatePerMile`, for example `D001 LAnderson 1.50`
- Monthly files such as `jan26.txt`: one line per driver as `ID Miles`, for example `D001 4000`

# Pay and tax
Pay is miles multiplied by the driver's rate. Tax is 20% of annualised pay above £12,570, applied monthly.

# Output
Each output file has one driver per line: `ID PayBeforeTax PayAfterTax`, for example `D001 6000.00 5009.50`.

# Changes since University submission
Fixed the output file formatting, reset driver data between months, fixed the repeated Return key press, and added the add-payroll option.
