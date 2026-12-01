//  main.cpp
//  Assignment 2 cpp
//  Created by Mohammed Faiz Patel on 10/02/2026.

//for pound sign: https://stackoverflow.com/questions/3831289/inserting-a-£-sign-in-an-output-string-in-c
//Prof. Hank Stalica (youtube) used for sorting/#include <algorithm> and classes.
//https://cplusplus.com/forum/beginner/101911/ for ios:: things
//for locale https://en.cppreference.com/w/cpp/locale/locale.html
//For testing filestream, https://www.youtube.com/watch?v=_yk0_o4zWpk&list=PLaatXkJEXKyJ3KnOMlbPE2jCVrHmRULUB&index=3

#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <vector>
#include <limits>
#include <algorithm>
#include <locale> //cppreference.com

using namespace std;

class driverInfo
{
private:
    
    string driverID;
    string driverName;
    double ratePerMile;
    int milesThisMonth;
    double payBeforeTax;
    double payAfterTax;

public:
    
    driverInfo(string id, string name, double rate) //parameters to bring info into the class.
    {
        driverID = id;
        driverName = name;
        ratePerMile = rate;
        milesThisMonth = 0;
        payBeforeTax = 0.0;
        payAfterTax = 0.0;
    }
    
    //GETTERS
    string getID() const { return driverID; } //Getters to read values added in by the user.
    string getName() const { return driverName; }
    double getRate() const { return ratePerMile; }
    int getMiles() const { return milesThisMonth; }
    double getPayBeforeTax() const { return payBeforeTax; }
    double getPayAfterTax() const { return payAfterTax; }
    
    //SETTERS - Used to modify the values by changing existing values and adding the new values from the users.
    void setMiles(int miles)
    {
        milesThisMonth = miles;
    }
    void setPayBeforeTax(double pay)
    {
        payBeforeTax = pay;
    }
    
    void calculateTax();
};

void driverInfo::calculateTax() //function for class thus ::
{
    double annualPay = 12 * payBeforeTax; // x12 so, it can be deductible when x - 12750 is done.
    
    if (annualPay > 12570)
    {
        double payTaxable = annualPay - 12570;
        double annualTax = 0.2 * payTaxable; // 20% tax for this requirement.
        double monthlyTax = annualTax / 12;  // Local variable used because the variable is only used in this instance and temporarily.
        payAfterTax = payBeforeTax - monthlyTax; // divide 12 so, the number correlates with payBeforeTax.
    }
    else
    {
        payAfterTax = payBeforeTax;
    }
}

struct fileData
{
    string filename;
    vector<driverInfo> drivers;
};

void fixUpper(string& str)
{
    for (int i = 0; i < str.length(); i++)
    {
        str[i] = toupper(str[i]);
    }
}

void cinFail()
{
    //found out about cin clear and ignore and '\n' from lab tutor.
    cin.clear(); // clear used to clear the failed state/ failed cin
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // ignore discards invalid input until the numerical limit of c++ is reached
}

void spacer()
{
    const int SPACER_COUNT = 10;
    
    for (int i = 0; i < SPACER_COUNT; i++) //10 used so that the gap can be safely executed and the next line shows up in the line below.
    {
        cout << " ";
    }
    
    cout << endl;
}

void handleError(const string& filename, const string& errorMessage)
{
    ofstream errorLog("errors.txt", ios::app);  // Append mode (adding to the file)
    errorLog << filename << "" << errorMessage << endl;
    errorLog.close();
}

void menuOptions()
{
    spacer();
    cout << "Select an option below:" << endl;
    spacer();
    cout << "1. Check payroll" << endl;
    cout << "2. Add payroll" << endl;
    cout << "3. Search payroll" << endl;
    cout << "4. Display sorted drivers" << endl;
    cout << "5. Exit" << endl;
    spacer();
    
   cout << "enter your option number here: ";
}

void checkPayroll ()
{
    cout << "Which payroll do you want to see?" << endl;
    spacer();
    cout << "1. January 26" << endl;
    spacer();
    cout << "2. February 26" << endl;
    spacer();
    cout << "3. March 26" << endl;
    spacer();
    cout << "4. April 26" << endl;
    spacer();
    cout << "5. drivers" << endl;
    spacer();
    cout << "6. drivers42" << endl;
}

// To compare by rate (ascending)
bool compareByRate(const driverInfo& a, const driverInfo& b)
{
    return a.getRate() < b.getRate();
}

// To compare by miles (ascending)
bool compareByMiles(const driverInfo& a, const driverInfo& b)
{
    return a.getMiles() < b.getMiles();
}

// To compare by pay before tax (ascending)
bool compareByPay(const driverInfo& a, const driverInfo& b)
{
    return a.getPayBeforeTax() < b.getPayBeforeTax();
}

void searchMenu()
{
    cout << "what do you want to search by?" << endl;
    spacer();
    cout << "1. search by ID" << endl;
    cout << "2. Search by name" << endl;
    cout << "3. Return to menu" << endl;
}

void searchID(const vector<driverInfo>& drivers) //Search function to find driver's details
{
    bool found = false;
    string searcherID; //string can take driver ID best since it can take numbers and letters.
    
    cout << "What is the driver ID?" << endl;
    cout << "Driver ID: ";
    
    cin >> searcherID;
    cinFail();
    
    fixUpper(searcherID); //will be able to find driver ID without case sensitivity issues.
    
    for (int i = 0; i < drivers.size(); i++)
    {
        string driverID = drivers[i].getID();
        
        fixUpper(driverID);
        
        if (driverID == searcherID) //Upper allows this to happen.
        {
            found = true;
            
            cout << "Driver ID found:" << endl;
            
            cout << left;
            cout << setw(7) << drivers[i].getID();
            cout << setw(11) << drivers[i].getName();
            cout << setw(10) << drivers[i].getMiles();
            cout << setw(10) << fixed << setprecision(2) << drivers[i].getPayBeforeTax();
            cout << setw(10) << fixed << setprecision(2) << drivers[i].getPayAfterTax();
            cout << endl;
            
            break; //Used to stop the algo from searching once found.
        }
    }
    
    if (!found) //using the actual variables in if agument was causing issues so, used the bool.
    {
        cout << "Driver not found, please try again." << endl;
    }
}

void searchName(const vector<driverInfo>& drivers)
{
    bool found = false;
    setlocale(LC_ALL, "");
    string searcherName;
    
    cout << "State the driver name below." << endl;
    cout << "Driver name: ";
    
    cin >> searcherName;
    cinFail();
    
    fixUpper(searcherName);
    
    for (int i = 0; i < drivers.size(); i++)
    {
        string driverName = drivers[i].getName();
        fixUpper(driverName);
        
        if (driverName.find(searcherName) != string::npos) //saw npos on Design Gurus
        {
            found = true;
            
            cout << "Driver ID found:" << endl;
            
            cout << left;
            cout << setw(7) << drivers[i].getID();
            cout << setw(11) << drivers[i].getName();
            cout << setw(10) << drivers[i].getMiles();
            cout << setw(10) << fixed << setprecision(2) << drivers[i].getPayBeforeTax();
            cout << setw(10) << fixed << setprecision(2) << drivers[i].getPayAfterTax();
            cout << endl;
        }
    }
    
    if (!found)
    {
        cout << "No drivers found with that name." << endl;
    }
    
}

void searchDriver(const vector<driverInfo>& drivers)
{
    searchMenu();
    
    int searchOption;
    cin >> searchOption;
    
    cinFail();
    
    if (searchOption == 1)
    {
        searchID(drivers); // Function searches Driver IDs here
    }
    else if (searchOption == 2)
    {
        searchName(drivers); //Function presents and searches driver names here
    }
    else if (searchOption == 3)
    {
        cout << "Returning to main menu." << endl;
    }
    else
    {
        cout << "Invalid option." << endl;
    }
}

void emptyJan26(string& filename, vector<driverInfo>& drivers) //Used so, if there's no value in drivers vector then jan26 values can be used.
{
    ifstream infile;
    infile.open(filename);
    
    string line;

    if (!infile)
    {
        handleError(filename, "File could not be opened");
        cout << "Error: Cannot open file." << endl;
        return;
    }
    
    while (getline(infile, line))
    {
        stringstream ss(line);
        
        string id;
        string name;
        double rate;
        
        ss >> id; //stringstream used to read the id, name and rate.
        ss >> name;
        ss >> rate;
        
        driverInfo driver(id, name, rate);
        
        drivers.push_back(driver); //pushes back a single driver hence, the parameter driver. Drivers since, the vector holds info on multiple drivers.
    }
}

void processPayFile(const string& filename, vector<driverInfo>& drivers)
{
    ifstream infile(filename);
    string line;
    setlocale(LC_ALL, "");
    
    if (!infile)
    {
        handleError(filename, "File could not be opened");
        cout << "Error opening " << filename << ", please try again later.";
        return;
    }
    
    if (drivers.size() == 0) //If drivers.size == 0,
    {
        string driverFile = "drivers.txt";
        emptyJan26(driverFile, drivers);
    }
    
    for (int i = 0; i < drivers.size(); i++)
    {
        drivers[i].setMiles(0);
        drivers[i].setPayBeforeTax(0);
        drivers[i].calculateTax();
    }
    
    while (getline(infile, line)) //uses the names vector to push the names back into the names vector
    {
        stringstream ss(line); //used to extract id, name and rate in this case from the file.
         
        string id;
        double miles;
        bool found = false;
        
        ss >> id;
        ss >> miles;
        
        for (int i = 0; i < drivers.size(); i++) // For loop for ID finding which then gets driver details.
        {
            string upperID = drivers[i].getID();
            string upperFileID = id;
            fixUpper(upperID);
            fixUpper(upperFileID);
            
            if (upperID == upperFileID)
            {
                found = true;
                
                double pay = miles * drivers[i].getRate();
                drivers[i].setMiles(miles);
                drivers[i].setPayBeforeTax(pay);
                drivers[i].calculateTax();
            }
        }
        
        if (!found)
        {
            stringstream ss;
            ss << "Driver ID " << id << " not found in database";
            string errorMsg = ss.str(); //used so, if file doesn't work, it can be known.
            handleError(filename, errorMsg);
            
        }
    }
    
    //OUTPUT ALGORITHM
    cout << "========== " << filename << " PAYROLL RESULTS ===========" << endl;
    
    string outputFilename = filename.substr(0, filename.length() - 4) + "_output.txt"; //Takes off the last 4 characters of the file name which is, in this case, '.txt'
    
    ofstream outfile(outputFilename); //output for filename,
    {
        cout << left; //all columns oriented towards the left.
        cout << setw(7) << "ID" << setw(10) << "Name" << setw(12) << "miles" << setw(10) << "PreTax" << setw(10) << "PostTax" << endl;
        
        for (int i = 0; i < drivers.size(); i++)
        {
            outfile << drivers[i].getID() << " ";
            
            cout << left;
            cout << setw(7) << drivers[i].getID();
            cout << setw(11) << drivers[i].getName();
            cout << setw(10) << drivers[i].getMiles();
            cout << setw(10) << fixed << setprecision(2) << drivers[i].getPayBeforeTax(); //Set precision for the 2 digits at the end to make pence or for more payment like look.
            cout << setw(10) << fixed << setprecision(2) << drivers[i].getPayAfterTax();
            outfile << fixed << setprecision(2) << drivers[i].getPayBeforeTax() << " ";
            outfile << fixed << setprecision(2) << drivers[i].getPayAfterTax() << endl;
            cout << endl; //easier since theres no hassle with where to put the endl and works to create next line correctly.
        }
        
        outfile.close();
    }
    
    spacer();
    cout << "Press return for main menu." << endl;
    
    cin.get();
}

void processApril(vector<driverInfo>& drivers)
{
    ifstream infile("apr26.txt");
    string line;
    int lineNumber = 0;
    
    if (!infile)
    {
        handleError("apr26.txt", "File could not be opened");
        cout << "Error opening apr26.txt" << endl;
        return;
    }
    
    if (drivers.size() == 0)
    {
        string driverFile = "drivers.txt";
        emptyJan26(driverFile, drivers);
    }
    
    for (int i = 0; i < drivers.size(); i++)
    {
        drivers[i].setMiles(0);
        drivers[i].setPayBeforeTax(0);
        drivers[i].calculateTax();
    }
    
    while (getline(infile, line))
    {
        lineNumber++;
        stringstream ss(line);
        
        string id;
        double miles;
        bool found = false;
        
        // Reads the ID first
        ss >> id;
        
        // Check if ID is missing
        if (id.empty())
        {
            string errorMsg = "Line " + to_string(lineNumber) + ": Missing driver ID";
            handleError("apr26.txt", errorMsg);
            continue;
        }
        
        // Used to try read miles
        if (!(ss >> miles))
        {
            string errorMsg = "Line " + to_string(lineNumber) + ": Missing miles for ID " + id;
            handleError("apr26.txt", errorMsg);
            continue; // Skips line
        }
        
        // Check if miles is valid (non-negative)
        if (miles < 0)
        {
            string errorMsg = "Line " + to_string(lineNumber) + ": Invalid miles (" + to_string(miles) + ") for ID " + id;
            handleError("apr26.txt", errorMsg);
            continue;
        }
        
        for (int i = 0; i < drivers.size(); i++)
        {
            string upperID = drivers[i].getID();
            string upperFileID = id;
            fixUpper(upperID);
            fixUpper(upperFileID);
            
            if (upperID == upperFileID)
            {
                found = true;
                double pay = miles * drivers[i].getRate();
                drivers[i].setMiles(miles);
                drivers[i].setPayBeforeTax(pay);
                drivers[i].calculateTax();
                break;
            }
        }
        
        if (!found)
        {
            string errorMsg = "Line " + to_string(lineNumber) + ": ID " + id + " not found in database";
            handleError("apr26.txt", errorMsg);
        }
    }
    
    infile.close();
    
    // Output results to apr26_output.txt
    string outputFilename = "apr26_output.txt";
    ofstream outfile(outputFilename);
    
    cout << "========== APRIL 26 PAYROLL RESULTS ===========" << endl;
    cout << left;
    cout << setw(10) << "ID" << setw(18) << "Name" << setw(10) << "Miles"
         << setw(12) << "Before Tax" << setw(12) << "After Tax" << endl;
    
    for (int i = 0; i < drivers.size(); i++)
    {
        outfile << drivers[i].getID() << " "
                << fixed << setprecision(2) << drivers[i].getPayBeforeTax() << " "
                << drivers[i].getPayAfterTax() << endl;
        
        cout << left << setw(10) << drivers[i].getID();
        cout << left << setw(15) << drivers[i].getName();
        cout << right << setw(10) << drivers[i].getMiles();
        cout << right << setw(12) << fixed << setprecision(2) << drivers[i].getPayBeforeTax();
        cout << right << setw(12) << fixed << setprecision(2) << drivers[i].getPayAfterTax();
        cout << endl;
    }
    
    outfile.close();
    
    spacer();
    cout << "Press return for main menu." << endl;
    cin.get();
}

void processdriverstxt(vector<driverInfo>& drivers)
{
    drivers.clear(); //clears drivers vector for next try.
    ifstream infile("drivers.txt"); //calls drivers.txt
    
    string line;
    
    if (!infile)
    {
        cout << "Error opening drivers.txt, please try again later.";
        return;
    }
    
    while (getline(infile, line)) //uses the names vector to push the names back into the names vector.
    {
        stringstream ss(line); //used to extract id, name and rate in this case from the file.
        
        string id;
        string name;
        double rate;
        
        ss >> id; //stringstream used to read the id, name and rate.
        ss >> name;
        ss >> rate;
        
        driverInfo driver(id, name, rate);
        
        drivers.push_back(driver); //pushes back a single driver hence, the parameter driver. Drivers since, the vector holds info on multiple drivers.
    }
    
    infile.close();
    
    for (int i = 0; i < drivers.size(); i++) //a range based for loop for driver names to prompt driver
    {
        int miles;
        driverInfo& driver = drivers[i];  // Get the current driver
        
        cout << "Enter miles for " << driver.getName() << ": ";
        cin >> miles;
        
        while (cin.fail() || miles < 0)
        {
            cinFail();
            cout << "Invalid input. Enter a non‑negative number: ";
            
            cin >> miles;
        }
        
        driver.setMiles(miles); //Used to store miles in the driver vector.
            
        driver.setPayBeforeTax(miles * driver.getRate());
        driver.calculateTax(); //Placed here so, void is called after the pay is known
    }
    
    spacer();
    
    cout << "============= PAYROLL SUMMARY =============" << endl;
    
    spacer();
    
    cout << left; //text alignment gets set to the left, setw() = set width.
    cout << setw(10) << "ID" << setw(15) << "Name" << setw(10) << "Rate" << setw(10) << "Miles" << setw(10) << "Before tax" << setw(10) << "After tax" << endl;
    
    for (int i = 0; i < drivers.size(); i++) //a range based for loop for driver names to prompt driver
    {
        driverInfo& driver = drivers[i];  // Get the current driver
        
        cout << left << setw(10) << driver.getID();
        cout << left << setw(10) << driver.getName();
        cout << right << setw(10) << fixed << setprecision(2) << driver.getRate();
        cout << right << setw(10) << driver.getMiles();
        cout << right << setw(9) << fixed << setprecision(2) << driver.getPayBeforeTax();
        cout << right << setw(9) << fixed << setprecision(2) << driver.getPayAfterTax();
        
        cout << endl;
        spacer();
    }
    
    spacer();
    cout << "Press return for main menu." << endl;
    cin.ignore();
    cin.get();
}

void processDrivers42()
{
    ifstream infile("drivers42.txt"); //Calls drivers42.txt
    vector<string> names;
    string name;
    
    if (!infile) //Error message for when the file gets called.
    {
        cout << "Error opening drivers42.txt, please try again later.";
        return;
    }
    
    while (getline(infile, name)) //uses the names vector to push the names back into the names vector
    {
        names.push_back(name);
    }
    
    infile.close();
    
    for (const string& driverName : names) //a range based for loop for driver names to prompt driver
    {
        int miles;
        double rate;
        
        cout << "Enter miles for " << driverName << ": ";
        cin >> miles;
        
        while (cin.fail() || miles < 0)
        {
            cinFail();
            cout << "Invalid input. Enter a non‑negative number: ";
            cin >> miles;
        }
        
        cout << "Enter rate per mile: ";
        cin >> rate;
        
        while (cin.fail() || rate < 0)
        {
            cinFail();
            cout << "Invalid input. Enter a non‑negative rate: ";
            cin >> rate;
        }
        
        double pay = miles * rate;
        cout << fixed << setprecision(2) << "Pay: £" << pay << endl;
    }
}

void displaySortedDrivers(const vector<driverInfo>& drivers)
{
    vector<driverInfo> sortedDrivers = drivers;
    
    cout << "What do you wish to sort by?" << endl;
    cout << "1. Rate per mile" << endl;
    cout << "2. Miles driven" << endl;
    cout << "3. Total pay (pre-tax)" << endl;
    
    int sortedChoice;
    cin >> sortedChoice;
    cinFail();
    
    if (sortedChoice == 1)
    {
        sort(sortedDrivers.begin(), sortedDrivers.end(), compareByRate);
    }
    else if (sortedChoice == 2)
    {
        sort(sortedDrivers.begin(), sortedDrivers.end(), compareByMiles);
    }
    else if (sortedChoice == 3)
    {
        sort(sortedDrivers.begin(), sortedDrivers.end(), compareByPay);
    }
    
    cout << "========== SORTED DRIVERS ==========" << endl; //In table format.
    cout << left;
    cout << setw(10) << "ID" << setw(15) << "Name" << setw(10) << "Rate" << setw(10) << "Miles" << setw(12) << "Before Tax" << setw(12) << "After Tax" << endl;

    for (int i = 0; i < sortedDrivers.size(); i++)
    {
        cout << left << setw(10) << sortedDrivers[i].getID();
        cout << left << setw(15) << sortedDrivers[i].getName();
        cout << right << setw(10) << fixed << setprecision(2) << sortedDrivers[i].getRate();
        cout << right << setw(10) << sortedDrivers[i].getMiles();
        cout << right << setw(12) << fixed << setprecision(2) << sortedDrivers[i].getPayBeforeTax();
        cout << right << setw(12) << fixed << setprecision(2) << sortedDrivers[i].getPayAfterTax();
        cout << endl;
    }
}

void addFile(vector<driverInfo>& drivers) //Function to Add '.txt' files into the payroll.
{
    string filename;
    
    cout << "Enter payroll name (e.g. Jan.txt)" << endl;
    cin >> filename;
    
    cinFail();
    
    if (filename.length() < 5 || filename.substr(filename.length() - 4) != ".txt") //if there is no '.txt' in the input.
    {
        cout << "file name must end in .txt" << endl;
        return;
    }
    
    ifstream test(filename);
    
    if (!test) //This is if the file is not found.
    {
        handleError(filename, "File could not be opened");
        
        cout << filename << " cannot be opened. Please check the name and try again." << endl;
        
        return;
        
    }
    
    test.close();
    
    processPayFile(filename, drivers);
}

int main()
{
    ofstream clearLog("errors.txt", ios::trunc);
    clearLog.close();
    vector<driverInfo> drivers;
    vector<fileData> allData;
    string filename;
    int menuOption;
    
    cout << "Welcome to the payroll." << endl;
    
    do
    {
        menuOptions();
        
        cin >> menuOption;
        cinFail();
        
        switch (menuOption)
        {
            case 1:
            {
                checkPayroll();
                
                int payrollOption;
                cin >> payrollOption;
                cinFail();
                
                if (payrollOption == 1)
                {
                    processPayFile("jan26.txt", drivers);
                }
                else if (payrollOption == 2)
                {
                    processPayFile("feb26.txt", drivers);
                }
                else if (payrollOption == 3)
                {
                    processPayFile("mar26.txt", drivers);
                }
                else if (payrollOption == 4)
                {
                    processApril(drivers);
                }
                else if (payrollOption == 5)
                {
                    processdriverstxt(drivers);
                }
                else if (payrollOption == 6)
                {
                    processDrivers42();
                }
                
                
                break;
            }
            case 2:
            {
                addFile(drivers);
                
                break;
            }
            case 3:
            {
                searchDriver(drivers);
                
                break;
            }
            case 4:
            {
                displaySortedDrivers(drivers);
                
                break;
            }
            case 5:
            {
                cout << "Exiting payroll, Goodbye." << endl;
                
                break;
            }
            default:
            {
                spacer();
                cout << "Invalid option, please use numbers 1-5." << endl;
            }
        }
        
    }while (menuOption != 5);
        
        return 0;
        
}
