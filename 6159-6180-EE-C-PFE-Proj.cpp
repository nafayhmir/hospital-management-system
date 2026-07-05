#include <iostream>
using namespace std;
#include <string>
#include <fstream>
#include <iomanip>
#include <cstring>
#include "whydontihavec11.h"


class Patient
{
    int patID;
    string name;
    int age;
    string gen;
    string contact;
    double bal;

public:
    Patient()  
    {
        patID = 0;
        age = 0;
        bal = 0.0;
    }
    //set and get functions for "ENCAPSULATION"-R
    void setpatID(int id) 
    { 
        patID = id; 
    }

    void setName(string n) 
    { 
        name = n;
    }

    void setAge(int a) 
    { 
        age = a;
    }

    void setgen(string g)
    { 
        gen = g; //gender obviuisuly  -n
    }

    void setContact(string c) 
    { 
        contact = c; 
    }

    void setbal(double b) 
    { 
        bal = b; 
    }
    
    int getpatID() 
    { 
        return patID; 
    }
    
    string getName() 
    { 
        return name; 
    }

    int getAge() 
    { 
        return age; 
    }

    string getgen() 
    { 
        return gen; 
    }

    string getContact() 
    { 
        return contact; 
    }

    double getbal() 
    { 
        return bal; 
    }

};

class Doctor
{
    int docID;
    string name;
    string spec;
    int exp;

public:
    Doctor() //same thing as Patient class
    {
        docID = 0;
        exp = 0;
    }

    void setDocId(int id) 
    { 
        docID = id; 
    }

    void setName(string n) 
    {
         name = n; 
    }
    
    void setspec(string s) 
    { 
        spec = s; 
    }

    void setexp(int e) 
    { 
        exp = e; 
    }

    int getDocId() 
    { 
        return docID; 
    }

    string getName() 
    { 
        return name; 
    }

    string getspec() 
    { 
        return spec;
    }

    int getexp()
    { 
        return exp; 
    }

};

class Appointment
{
    int patID;
    int doctorId;
    char date[11]; //max date mei char 11 hote? -R// baway null kahan ghusai ga 
    char time[10];

public:
    Appointment()
    {
        patID = 0;
        doctorId = 0;
        date[0] = '\0';
        time[0] = '\0'; //initialized as null-N
    }


    void setpatID(int id) 
    { 
        patID = id; 
    }

    void setDoctorId(int id) 
    { 
        doctorId = id; 
    }

    void setDate(const char* d) 
    { 
        strncpy(date, d, 10); //i want to say we can use some pre build functions but Nafayh email sir abt it-R
        date[10] = '\0'; // this verison of c is gonna make me lose my mind ;) -r
    }

    void setTime(const char* t) 
    { 
	    strncpy(time, t, 9); 
        time[9] = '\0'; 
    }
    
    int getpatID() 
    { 
        return patID; 
    }

    int getDoctorId() 
    { 
        return doctorId; 
    }

    char* getDate() 
    { 
        return date; 
    }

    char* getTime() 
    { 
        return time; 
    }
};

class Treatment
{
    int patID;
    string description;
    double cost;
    bool paid;

public:
    Treatment()
    {
        patID = 0;
        cost = 0.0;
        paid = false;
    }

    void setpatID(int id) 
    { 
        patID = id; 
    }

    void setDescription(string d) 
    { 
        description = d; 
    }

    void setCost(double c) 
    { 
        cost = c; 
    }

    void setPaid(bool p) 
    { 
        paid = p;
    }

    int getpatID() 
    { 
        return patID; 
    }

    string getDescription() 
    { 
        return description; 
    }

    double getCost() 
    { 
        return cost; 
    }
    bool getPaid() 
    { 
        return paid; 
    }

};
int countLines(string fname)
{
    int count = 0;
    string line;
    ifstream fin(fname.c_str());
    if (fin.is_open() == false)
    {
        return 0;
    }
    // we could add exit program here 

    while (getline(fin, line))
    {

        if (line.length() > 0)
        {
            count++;
        }

    }
    fin.close();
    return count;
}

string* readlines( string fname, int &count)
{
    count =countLines(fname);
    string* lines = new string[count == 0 ? 1 : count];

    int idx =0;
    ifstream fin(fname.c_str());
    string line;
    while (getline(fin, line))
    {
        if (line.length() > 0)  //wth shawty???-N
        {
            lines[idx] = line;
            idx++;
        }
    }
    fin.close();
    count = idx;

    return lines;
    

}

int splitLine(string line, string parts[], int maxparts)
{
    int count = 0, start = 0;
    int length = (int)line.length();

    for (int i = 0; i <= length; i++)
    {
        if (i == length || line[i] == '#')
        {

            if (count < maxparts)
            {
                parts[count] = line.substr(start, i - start);
                count++;
            }
            start = i + 1;
        }

    }

    return count;

}
    bool already12(string t);
    string convertTo12Hour(string t )
    {   
        if (already12(t))
        {
            return t;
        }


        int hour =0, min =0;
        int cPos= -1;

        for (int i =0; i < t.length(); i++ )
        {
            if (t[i] == ':')
            {
                cPos =i;
                break;
            }

        }

    if (cPos == -1) 
    { 
        hour = strint(t); 
        min  = 0;        

    }
    else 
    { 
        hour = strint( t.substr(0, cPos) );

        min  = strint( t.substr(cPos+1)  );

    }

        string end = "AM";
        if (hour >= 12) 
            end = "PM";
        
        if (hour > 12) 
            hour -= 12;
        
        if (hour == 0) 
            hour = 12;
            

        string result = intStr(hour);

        if (min > 0)
        {
            string z = "";

            if (min < 10) 
                z = "0";
            
            result += ":" + z + intStr(min);

        }

        result += " " + end;
            
        
        return result;
    
    }
    
    bool already12 (string t) //if sir doesnt give us number iswtg -N
    {
        for (int i = 0; i < t.length() - 1; i++)
        {
            if ( (t[i] == 'A' && t[i+1] == 'M') || (t[i] == 'P' && t[i+1] == 'M') )
            {
                return true;
            }
        }

        return false;

    }

string convertDateFormat(string date)
{   
    /* 11-12-2026
     2026-12-11
     12-11-2026
     aik toh yeh format kaisay distinguish karou day month donay 2 digits hotay han -R


    */

    if (date.length() >= 10 && date[4] == '-')
    {
        string year = date.substr(0,4);
        string month = date.substr(5,2);
        string day = date.substr(8,2);
        return (month + "-" + day + "-" + year) ;    
    } 
// day month year ka rola, add validation check
    if (date.length() >= 10 && date[5] == '-' )
    {
        string year = date.substr(6);
        string month = date.substr(0, 2);
        string day = date.substr(3, 2);

        if (strint(month) > 12 )
        {   
            month = date.substr(3,2);
            day = date.substr(0,2);
        }
        return month + "-" + day + "-" + year;

    }
    return date;
}


bool isValidRecord(string id, string name, string contact)
{
    if (id.length() == 0 || name.length() == 0 || contact.length() == 0)
    {
        return false;
    }

    if (isDigitsOnly(contact) == false )
    {
        return false;
    }

    if (contact.length() != 11)
    {
        return false;
    }

    return true;

}

bool isValidRecord(string parts[], int count)
{
    for (int i = 0; i < count; i++)
    {
        if (parts[i].length() == 0)
        {
            return false;
        }
    }
    return true;
}

void removeDuplicatePatients()
{
    int total = countLines("patients.txt");

    if (total == 0) //why tf will have a file have 0 lines?-N
        return;


    int count = 0;  
    string* lines = readlines("patients.txt", count);


    int* idArr = new int[count];
    int* freq = new int[count];

    int idCount = 0;
    for (int i = 0; i < count; i++)
    {
        string parts[6];
        splitLine(lines[i], parts, 6);
        int pid = strint(parts[0]);
        bool found = false;

        for (int j = 0; j < idCount; j++)
        {
            if (idArr[j] == pid)
            {
                freq[j]++;
                found = true;
                break;
            }

        }

        if (found == false)
        {
            idArr[idCount] = pid;
            freq[idCount] = 1;
            idCount++;
        }

    }


    ofstream fout("patients.txt");
    for (int i = 0; i < count; i++)
    {
        string parts[6];
        splitLine(lines[i], parts, 6);
        int pid = strint(parts[0] );

        bool isDup = false;
        for (int j = 0; j < idCount; j++)
        {

            if (idArr[j] == pid && freq[j] > 1)
            {
                isDup = true;
                cout << "Duplicate patient ID " << pid << " Found and Excluded." << endl;
                break;
            }

        }


        if (isDup == false)
        {
            fout << lines[i] << endl;
        }
    }

    fout.close();
    delete[] lines;
    delete[] idArr;
    delete[] freq;

}

void cleanFile()
{
    cout <<endl<< "Cleaning and validating files..." << endl;
    // patients cleaning 
    {
        int total = countLines("patients.txt");
        if (total > 0)
        {   
            int count =0;
            string* lines = readlines("patients.txt" , count);
            
            ofstream fout("patients.txt");
            for (int i = 0; i < count; i++)
            {
                string parts[6];
                int n = splitLine(lines[i], parts, 6);

                if (n < 5)
                {
                    cout << "Removed incomplete patient record: " << lines[i] << endl;
                    continue;
                }

                string id = parts[0];
                string name = parts[1];
                string age = parts[2];
                string gen = parts[3];
                string contact = parts[4];

                if (gen == "M") 
                    gen = "Male";
                if (gen == "m") 
                    gen = "Male";

                if (gen == "F") 
                    gen = "Female";
                if (gen == "f") 
                    gen = "Female";
                
                if (gen != "Male" && gen != "Female" && gen != "M" && gen != "F" && gen != "f" && gen != "m")
                {
                    gen = "Not Specified";
                    continue;
                
                }                         


                if ( isValidRecord(id , name, contact ) == false)
                {

                    cout << "Removed invalid patient record (bad contact/missing fields): " << lines[i] << endl;
                    continue;
                }

                
                fout << id << "#" << name << "#" << age << "#"<< gen << "#" << contact << "#" << parts[5] << endl;
            }
            fout.close();
            delete[] lines;
        }

    }
    // baway crate fuction instead for dupe patients cause variable names messing things up
    removeDuplicatePatients(); 

    {
        int total = countLines( "appointments.txt");
        if (total > 0)
        {   
            int count =0;
            string* lines = readlines("appointments.txt", count);

            ofstream fout("appointments.txt");
            for (int i = 0; i < count; i++)
            {
                string parts[4];

                int n = splitLine(lines[i], parts, 4);

                if (n < 4 || isValidRecord(parts, 4) == false )
                {
                    continue;
                }

                string pid = parts[0];
                string did = parts[1];
                string date = convertDateFormat(parts[2]) ;
                string time12 = convertTo12Hour(parts[3]);


                fout << pid << "#"<< did << "#"<< date <<"#"<<time12 << endl;

            }

            fout.close();

            delete[] lines;

        }

    }

        int total = countLines("doctors.txt");
            if (total > 0) 
            {
                int count =0;
                string* lines = readlines("doctors.txt", count );

                ofstream fout("doctors.txt");

                for (int i = 0; i < count; i++) 
                {
                    string parts[4]; 
                    int n = splitLine(lines[i], parts, 4);


                if (n == 4 && isValidRecord(parts, 4)) 
                        fout << lines[i] << endl;
                

                else cout << "Removed incomplete doctor record (missing info or Experience): " << lines[i] << endl;
                
                }

                fout.close();

                delete[] lines;

            }

    cout << "File cleaning complete."<<endl << endl;
}


Patient* loadPatients(int& count)
{
    count = countLines("patients.txt");
    Patient* arr = new Patient[count == 0 ? 1 : count];

    int idx = 0;
    ifstream fin("patients.txt");
    string line;

    while (getline(fin, line) )
    {
        if (line.length() == 0) 
            continue;

        string parts[6];
        int n = splitLine(line, parts, 6);

        if (n < 5) 
        continue;
        
        arr[idx].setpatID( strint(parts[0]) );
        arr[idx].setName(parts[1]);
        arr[idx].setAge(strint(parts[2]) );
        arr[idx].setgen(parts[3] );
        arr[idx].setContact(parts[4]);
        arr[idx].setbal(stringToDouble(parts[5]) );

        idx++;

    }

    fin.close();
    count = idx;
    return arr;

}

Doctor* loadDoctors( int& count)
{
    count = countLines("doctors.txt");

    Doctor* arr = new Doctor[count == 0 ? 1 : count];

    int idx = 0;
    ifstream fin( "doctors.txt");
    string line;

    while ( getline(fin, line) )
    {
        if (line.length() == 0) 
            continue;

        string parts[4];
        int n = splitLine(line, parts, 4);

        if (n < 3) 
            continue;

        arr[idx].setDocId(strint(parts[0]) );
        arr[idx].setName(parts[1] );
        arr[idx].setspec(parts[2]);
        arr[idx].setexp(strint(parts[3]));

        idx++;

    }
    fin.close();

    count = idx;
    return arr;

}

bool idExists(string fname, int id )
{
    int count = 0;
    string* lines = readlines(fname, count);

    for (int i = 0; i < count; i++)
    {
        string parts[6];
        splitLine(lines[i], parts, 6);

        if (strint(parts[0]) == id)
        {
            delete[] lines;
            return true;
        }

    }

    delete[] lines;
    return false;

}

void viewPatients() //finally smthn esy -N
{
    int count = 0;
    Patient* patients = loadPatients(count);

    if (count == 0)
    {
        cout << "No patient records found." << endl;
        delete[] patients;
        return;

    }


    cout << endl<<"========== All Patients ==========" << endl;

    for (int i = 0; i < count; i++)
    {
        cout << "ID       : " << patients[i].getpatID() << endl;
        cout << "Name     : " << patients[i].getName() << endl;
        cout << "Age      : " << patients[i].getAge() << endl;
        cout << "Gender   : " << patients[i].getgen() << endl;
        cout << "Contact  : " << patients[i].getContact() << endl;
        cout << "Balance  : " << patients[i].getbal() << endl;
        cout << "----------------------------------" << endl;
    }

    delete[] patients;

}

void addPatient()
{

    int id;
    string name, gen, contact;
    int age;
    double bal;

    cout << endl<< "--- Add New Patient ---" << endl;

    cout << "Enter Patient ID : ";
    string idStr;
    getline(cin, idStr);

    if (isDigitsOnly(idStr) == false || idStr.length() == 0)
    {
        cout << "Invalid ID. Numbers only." << endl;
        return;
    }

     id = strint(idStr);

    cout << "Enter Name       : "; 
    getline(cin, name);

    cout << "Enter Age        : "; 
    cin >> age;
    cin.ignore();

    cout << "Enter Gender     : "; 
    getline(cin, gen);

    if (gen != "Male" && gen != "Female" && gen != "M" && gen != "F" && gen != "f" && gen != "m")
    {
        cout << "Invalid gender. Enter Male or Female." << endl;
       return;
       
    }         

    cout << "Enter Contact    : ";
    getline(cin, contact);

    // yahan par number par limit check daldena
    cout << "Enter Balance    : "; 
    cin >> bal;

        if (contact.length() != 11)
    {
        cout<<"Invalid Contact"<<endl;
        return ;
    }

    if (isValidRecord(intStr(id), name, contact) == false)
    {
        cout << "Invalid record. Patient not added." << endl;
        return;
        
    }
    
    if (idExists("patients.txt", id) == true)
    {
        cout << "Patient ID already exists. Not added." << endl;
        return;
    }


    ofstream fout("patients.txt", ios::app);
    fout << id << "#" << name <<"#" <<age << "#"<< gen << "#" << contact << "#" << bal << endl;
    fout.close();

    cout << "Patient added successfully." << endl;


}

void updatePatient() //bro im telling you all of this is copy paste-R
{
    
    int uID;
    cout <<endl <<"Enter Patient ID to update: ";
    cin >> uID;
    cin.ignore();

    if (idExists("patients.txt", uID) == false)
    {
        cout << "Patient not found." << endl;
        return;
    }    


    int count = 0;
    Patient* patients = loadPatients(count);

    bool found = false;
    for (int i = 0; i < count; i++)
    {

        if ( patients[i].getpatID() == uID)
        {
            found = true;

            cout << "Current Name    : " << patients[i].getName() << endl;
            cout << "Current Age     : " << patients[i].getAge() << endl;
            cout << "Current Gender  : " << patients[i].getgen() << endl;
            cout << "Current Contact : " << patients[i].getContact() << endl;
            cout << "Current Balance : " << patients[i].getbal() << endl;

            string name, gen, contact;
            int age;
            double bal;

            cout << "New Name    : "; 
            getline(cin, name);

            cout << "New Age     : "; 
            cin >> age;
            cin.ignore();

            cout << "New Gender  : "; 
            getline(cin, gen);
// shoudnt we use func for this -N
// nah just c and v
            if (gen != "Male" && gen != "Female" && gen != "M" && gen != "F" && gen != "f" && gen != "m")
            {
                cout << "Invalid gender. Enter Male or Female." << endl;
            return;
            
            }                 

            cout << "New Contact : ";
             getline(cin, contact);

            cout << "New Balance : ";
             cin >> bal;

            if (contact.length() != 11) //damn it feels like were doing CS instead atp
            {
                cout << "Invalid contact. Must be 11 digits." << endl;

                delete[] patients;
                return;
            }

            if (isValidRecord(intStr(uID), name, contact) == false)
            {
                cout << "Invalid record. Patient not updated." << endl;

                delete[] patients;
                return;

            }             

            patients[i].setName(name);
            patients[i].setAge(age);
            patients[i].setgen(gen);
            patients[i].setContact(contact);
            patients[i].setbal(bal);

            break;

        }


    }

    if (found == false)
    {
        cout << "Patient not found." << endl;
        delete[] patients;
        return;
    }

    ofstream fout("patients.txt");
    for (int i = 0; i < count; i++)
    {
        fout<< patients[i].getpatID() << "#" 
        << patients[i].getName() << "#"
         << patients[i].getAge() << "#"
        << patients[i].getgen() << "#"
        << patients[i].getContact() << "#"
        << patients[i].getbal() << endl;
    }

    fout.close();
        delete[] patients;

    cout << "Patient updated successfully." << endl;


}

void deletePatient()
{
    
    int uID;
    cout <<endl <<"Enter Patient ID to delete: ";
    cin >> uID;


    int count = 0;
    Patient* patients = loadPatients(count);

    bool found = false;

    ofstream fout("patients.txt");
    for (int i = 0; i < count; i++)
    {
        if (patients[i].getpatID() == uID)
        {
            found = true;

            cout << "Patient '" 
            << patients[i].getName() << "' deleted." << endl;

            continue;
        }
        fout << patients[i].getpatID() << "#"
            << patients[i].getName() << "#"
            << patients[i].getAge() << "#"
            << patients[i].getgen() << "#"
            << patients[i].getContact() << "#"
            << patients[i].getbal() << endl;

    }

    fout.close();
    if (found == false)
    {
        cout << "Patient not found." << endl;
    }
    delete[] patients;
}

// bro create same functions for doctors legit everything same justdiff names -r

void viewDoctors()
{
    int count = 0;
    Doctor* doctors = loadDoctors(count);

    if (count == 0)
    {
        cout << "No doctor records found." << endl;
        delete[] doctors;

        return;

    }

    cout << endl<< "========== All Doctors ==========" << endl;

    for (int i = 0; i < count; i++)
    {
        cout << "ID         : " << doctors[i].getDocId() << endl;
        cout << "Name       : " << doctors[i].getName() << endl;
        cout << "Specialty  : " << doctors[i].getspec() << endl;
        cout << "Experience : " << doctors[i].getexp() << " years" << endl;
        cout << "----------------------------------" << endl;
    }


    delete[] doctors;

}
// here use this instead of manually entering dr. -r
string  addDr(string name)
{
    if (name.length() >= 4 && name.substr(0, 4) == "Dr. ")
        return name;

    if (name.length() >= 3 && name.substr(0, 3) == "Dr.")
        return "Dr. " + name.substr(3);

    return "Dr. " + name;

}

void addDoctor()
{
    int id, exp;
    string name, spec;

    cout <<endl<< "--- Add New Doctor ---" << endl;

    cout << "Enter Doctor ID : ";
    string idStr;
    getline(cin, idStr);

    if (isDigitsOnly(idStr) == false || idStr.length() == 0)
    {
        cout << "Invalid ID. Numbers only." << endl;
        return;

    }
    id = strint(idStr);

    cout << "Enter Name      : "; 
    getline(cin, name);
    name = addDr(name);

    cout << "Enter Specialty : "; 
    getline(cin,spec);

    cout << "Enter Experience: "; 
    cin >> exp;


    if (idExists("doctors.txt", id) == true)
    {
        cout << "Doctor ID already exists. Not added." << endl;
        return;
    }


    ofstream fout("doctors.txt", ios::app);
    fout << id<< "#" << name << "#" << spec <<"#" << exp << endl;
    fout.close();

    cout << "Doctor added successfully." <<endl;

}

void updateDoctor()
{
    int uID;
    cout <<endl<< "Enter Doctor ID to update: ";
    cin >>uID;
    


    int count = 0;
    Doctor* doctors = loadDoctors(count);

    bool found = false;

    for (int i = 0; i < count;i++)
    {

        if (doctors[i].getDocId() == uID )
        {
            
            found = true;
            string name, spec;
            int exp;

            cin.ignore();
            cout << "New Name : "; 
                getline(cin, name);
                name = addDr(name);

            cout << "New Specialty : "; 
                getline(cin, spec);

            cout << "New Experience : "; 
                cin >> exp;
            
            string trecord[3] = { intStr(uID), name, spec};    

            if (isValidRecord(trecord, 3) == false)
            {
                cout << "Invalid input. Doctor not updated." << endl;
                delete[] doctors;
                return;
            }            

            doctors[i].setName(name);
            doctors[i].setspec(spec);
            doctors[i].setexp(exp);

            break;


        }

    }

    if (found == false)
    {
        cout << "Doctor not found."<< endl;
        delete[] doctors;


        return;
    }

    //baway you cant use append here
    ofstream fout("doctors.txt");
    for (int i = 0; i < count; i++)
    {
        fout << doctors[i].getDocId() << "#"
        << doctors[i].getName() << "#"
        << doctors[i].getspec() << "#"
     << doctors[i].getexp() << endl;

    }
    fout.close();
    delete[] doctors;


    cout << "Doctor updated successfully." << endl;


}

void deleteDoctor()
{
    int count = 0;
    Doctor* doctors = loadDoctors(count);

    int uID;
    cout << endl<<"Enter Doctor ID to delete: ";
    cin >> uID;


    bool found = false;
    ofstream fout("doctors.txt" );

    for (int i = 0; i < count; i++)
    {
        if ( doctors[i].getDocId() == uID)
        {
            found = true;
            cout << "Doctor '" << doctors[i].getName() << "' deleted." << endl;
            continue;
            //shoutout to python
        }

        fout << doctors[i].getDocId() << "#"
        << doctors[i].getName() << "#"
         << doctors[i].getspec() << "#"
      << doctors[i].getexp() << endl;

    }
    fout.close();

    if (found == false)
    {
        cout << "Doctor not found."<<endl  ;
    }

    delete[] doctors;

}
// damn bro cooked without my help -r
void sortDoctorsByexp() //one of the shittist func 
{
    int count = 0;
    Doctor* doctors = loadDoctors(count);

    if (count == 0)
    {
        cout << "No doctors to sort." << endl;
        delete[] doctors;

        return;
    }


    for (int i = 0; i < count - 1; i++)
    {
        // remove - i, no need for eficency confirm and recheck
        for (int j = 0; j < count - i - 1; j++)
        {
            if (doctors[j].getexp() < doctors[j + 1].getexp())
            {
                Doctor temp = doctors[j];
                doctors[j] = doctors[j + 1];
                doctors[j + 1] = temp;

            }

        }
    }


    cout <<endl<< "===== Doctors Sorted by Experience =====" << endl;
    for (int i = 0; i < count; i++)
    {
        cout << doctors[i].getName()<< " | "
        << doctors[i].getspec() << " | "
        << doctors[i].getexp() << " yrs" << endl;
    }
    delete[] doctors;
}

// damn yeh toh banana hi nahi tha, lets still use it - N
void sortDoctorsByID()
{
    int count =0;
    Doctor* doctors = loadDoctors(count);

    if (count == 0)
    {
        cout<<"No Docotrs to sort.  "<< endl;
        delete [] doctors;
        return;
    }
    
    for (int i =0; i< count -1 ; i++)
    {
        for (int j=0; j< count -1 ; j++)
        {
            if ( doctors[j].getDocId() < doctors[j+1].getDocId() )
            {
                Doctor temp = doctors[j];
                doctors[j] =  doctors[j+1];
                doctors[j+1]= temp;

            }

        }
    }

    cout <<endl<< "===== Doctors Sorted by ID =====" << endl;
    for (int i=0; i< count; i++)
    {   
        cout << doctors[i].getDocId()<< "|"
        << doctors[i].getName()<< "|"
        << doctors[i].getspec()<<"|"
        << doctors[i].getexp()<< "yrs" <<endl;

    }
    delete[] doctors;


}

void viewAppointments() //wtf why are we even designing this atp-N
{
    ifstream fin("appointments.txt");
    if (fin.is_open() == false)
    {
        cout << "No appointments file found." << endl;
        return;
    }

    cout <<endl<< "========== Appointments ==========" << endl;

    string line;
    bool any = false;

    while (getline( fin, line) )
    {

        if (line.length() == 0) 
        continue;

        string parts[4];
        splitLine(line, parts, 4);
        cout << "Patient ID : " << parts[0] << " | "
            << "Doctor ID : " << parts[1] << " | "
            << "Date : " << parts[2] << " | "
            << "Time : " << parts[3] << endl;

        any = true;
    }
    fin.close();


    if (any == false)
    {
        cout << "No appointments found." << endl;
    }

}

void bonuscheck() //istg if we dont get bonus marks ill kms-R
{

    int docId;
    string prefDate, prefTime;

    cout <<endl<< "--- Book Appointment (Slot Check) ---" <<endl;
    cout << "Enter Doctor ID: "; 
    cin >> docId;

    cin.ignore();
    cout << "Enter preferred Date (MM-DD-YYYY)  : "; 
    getline(cin, prefDate);

    cout << "Enter preferred Time (e.g 10:00 AM): "; 
    getline(cin, prefTime);


    bool taken = false;
    int aCount  = 0;
    string* lines = readlines("appointments.txt", aCount);

    for (int i=0; i<aCount; i++)
    {
        string parts[4];
        splitLine(lines[i], parts, 4);

        if ( strint(parts[1]) == docId && parts[2] == prefDate && parts[3] == prefTime )
        {
            taken = true;
            break;
        }
    }


    if (taken == false)
    {

        cout << "Slot is FREE!" <<endl;
        cout << "Enter Patient ID to book: ";
        int patId; 
        cin >> patId; 
        cin.ignore();

    int pCount = 0;
    Patient* patients = loadPatients(pCount);
    bool pFound = false;
    double bal = 0.0;

    for (int i = 0; i < pCount; i++)
    {
        if (patients[i].getpatID() == patId)
        {
            pFound = true;
            bal = patients[i].getbal();
            break;
        }
    }

    if (!pFound) 
    { cout << "Patient not found." << endl; 

        delete[] patients; 
        return; 
    
    }

    if (bal < 500) 
    { 
        cout << "Insufficient balance." << endl;

        delete[] patients; 
        return; 
    }        


        ofstream fout("appointments.txt", ios::app);
        fout << patId << "#" << docId << "#" << prefDate << "#" << prefTime <<endl;
        fout.close();

        cout << "Appointment booked successfully." <<endl;
        delete[] lines;
        return;

    }

    cout << "Slot is TAKEN. Searching for next free slot same day. " <<endl; //slot se yaad aya -N

    string slots[8] = {"09:00 AM", "10:00 AM", "11:00 AM", "12:00 PM","01:00 PM", "02:00 PM", "03:00 PM", "04:00 PM"};

    string altTime = "";
    bool   altFound = false;

    for (int t=0; t<8; t++)
    {

        if (slots[t] == prefTime) 
            continue;

        bool slotBusy = false;

        for (int i=0; i< aCount ; i++)
        {
            string parts[4];
            splitLine(lines[i], parts, 4);

            if ( strint(parts[1]) == docId && parts[2] == prefDate&& parts[3] == slots[t])
            {
                slotBusy = true;
                break;
            }
        }

        if (slotBusy == false)
        {
            altTime  = slots[t];
            altFound = true;
            break;
        }

    }

    delete[] lines;

    if (altFound)
    {

        cout << "Next available slot: " << altTime <<endl;

        cout << "Enter Patient ID to book: ";
        int patId; 
        cin >>patId; 
        cin.ignore();

        

        ofstream fout("appointments.txt", ios::app);
        fout << patId << "#" << docId <<"#" << prefDate << "#" << altTime <<endl;
        fout.close();

        cout <<"Appointment booked at " << altTime <<endl;

    }
    else cout << "No available slot for this doctor this day." <<endl;

}

void scheduleAppointment()
{
    int pid, did;
    string dateStr, timeStr;

    cout <<endl<< "--- Schedule Appointment ---" << endl;

    cout << "Enter Patient ID : "; 
    cin >> pid;
    
    if (idExists("patients.txt", pid) == false)
    {
        cout << "Patient ID not found." << endl;
        return;
    }

    cout << "Enter Doctor ID  : "; 
    cin >> did;
    cin.ignore();

    if (idExists("doctors.txt", did) == false)
    {
        cout << "Doctor ID not found." << endl;
                return;
    }    

    cout << "Enter Date (MM-DD-YYYY) : "; 
    getline(cin, dateStr);

    cout << "Enter Time (e.g. 10:00 AM) : "; 
    getline(cin, timeStr);

    if (already12(timeStr) == false)
    {
        cout << "Invalid time format. Use like 10:00 AM" << endl;
        return;
    }
    
    ofstream fout("appointments.txt", ios::app);
    fout << pid << "#" << did << "#" << dateStr << "#" << timeStr << endl;
        
    fout.close();
    cout << "Appointment scheduled successfully." << endl;


    

}

void cancelAppointment()
{
    int tPid, tDid;
    cout <<endl <<"Enter Patient ID for cancellation : "; 
    cin >> tPid;

    cout << "Enter Doctor ID for cancellation  : ";
    cin >> tDid;

    if (idExists("patients.txt", tPid) == false)
    { 
        cout << "Patient ID not found." << endl; 
        return; 
    }

    if (idExists("doctors.txt", tDid) == false)
    { 
        cout << "Doctor ID not found." << endl; 
        return; 
    }

    int total = countLines("appointments.txt");
    if (total == 0)
    {
        cout << "No appointments found." << endl;
        return;
    }

    int count = 0;
    string* lines = readlines("appointments.txt", count);
 

    bool found = false;
    ofstream fout("appointments.txt");
    for (int i = 0; i < count; i++)
    {
        string parts[4];
        splitLine(lines[i], parts, 4);
        if (strint(parts[0]) == tPid && strint(parts[1]) == tDid)
        {
            found = true;
            cout << "Appointment cancelled." << endl;
            continue;
        }

        fout << lines[i] << endl;

    }
    fout.close();

    if (found == false)
    {
        cout << "Appointment not found." << endl;
    }
    delete[] lines;
}



void viewTreatments()
{
    ifstream fin("treatments.txt");
    if (fin.is_open() == false)
    {
        cout << "No treatments file found." << endl;
        return;
    }
    cout <<endl<< "========== Treatments ==========" << endl;
    string line;
    bool any = false;
    while (getline(fin, line))
    {
        if (line.length() == 0) continue;
        string parts[4];
        splitLine(line, parts, 4);
        cout << "Patient ID  : " << parts[0] << endl;
        cout << "Description : " << parts[1] << endl;
        cout << "Cost        : " << parts[2] << endl;
        cout << "Paid        : " << parts[3] << endl;
        cout << "----------------------------------" << endl;
        any = true;
    }
    fin.close();
    if (any == false)
    {
        cout << "No treatment records found." << endl;
    }
}

void addTreatment()
{
    int pid;
    string description;
    double cost;
    string paidStr;

    cout <<endl <<"--- Add Treatment ---" << endl;

    cout << "Enter Patient ID : "; 
    cin >> pid;

    if (idExists("patients.txt", pid) == false)
    {
        cout << "Patient ID not found." << endl;
        return;
    }

    cin.ignore();
    cout << "Enter Description : "; 
    getline(cin, description);

    cout << "Enter Cost : "; 
    cin >> cost;

    cin.ignore();
    cout << "Paid? (true/false) : ";
    getline(cin, paidStr);


    ofstream fout("treatments.txt", ios::app);
    fout << pid << "#" << description << "#" << cost << "#" << paidStr << endl;
    fout.close();

    string status = (paidStr == "true") ? "Paid" : "Unpaid";

    ofstream bfout("bills.txt", ios::app);
    bfout <<pid << "#"<< cost << "#" <<  status<< endl;

    bfout.close();

    cout << "Treatment record added." << endl;

}

void updatePayment()
{
        int tPid;
        cout << endl << "Enter Patient ID to update payment: "; 
        cin >> tPid;

        int pCount = 0;
        Patient* patients = loadPatients(pCount);

        int pIdx = -1;
        for (int i = 0; i < pCount; i++)
        {
            if (patients[i].getpatID() == tPid)
            {
                pIdx = i;
                break;
            }
        }

        if (pIdx == -1)
        {
            cout << "Patient not found." << endl;
            delete[] patients;
            return;
        }


        double totalUnpaid = 0.0;
        int bCount = 0;
        string* blines = readlines("bills.txt", bCount);

        for (int i = 0; i < bCount; i++)
        {
            string parts[3];
            splitLine(blines[i], parts, 3);

            if (strint(parts[0]) == tPid && parts[2] == "Unpaid")
            totalUnpaid += stringToDouble(parts[1]);


        }

        if (totalUnpaid == 0.0)
        {
            cout << "No unpaid bills found for this patient." << endl;


            delete[] patients;
            delete[] blines;
            return;

        }

        double bal = patients[pIdx].getbal();

        cout << "Total Unpaid Bill : " << totalUnpaid << endl;
        cout << "Patient Balance   : " << bal          << endl;

        if (bal < totalUnpaid)
        {
            cout << "Insufficient balance." << endl;
            cout << "More needed         : " << totalUnpaid - bal << endl;
            cout << "Payment status not updated." << endl;
            delete[] patients;
            delete[] blines;
            return;
        }


        patients[pIdx].setbal(bal - totalUnpaid);

        ofstream pfout("patients.txt");
        for (int i = 0; i < pCount; i++)
        {
            pfout << patients[i].getpatID()   << "#"
            << patients[i].getName()    << "#"
            << patients[i].getAge()     << "#"
            << patients[i].getgen()     << "#"
            << patients[i].getContact() << "#"
             << patients[i].getbal()     << endl;
        }

        pfout.close();
        delete[] patients;


        ofstream bfout("bills.txt");
        for (int i = 0; i < bCount; i++)
        {
            string parts[3];
            splitLine(blines[i], parts, 3);

            if (strint(parts[0]) == tPid)
                parts[2] = "Paid";


            bfout << parts[0] << "#" << parts[1] << "#" << parts[2] << endl;
        }


        bfout.close();
        delete[] blines;


        int tCount = 0;
        string* tlines = readlines("treatments.txt", tCount);

        ofstream tfout("treatments.txt");
        for (int i = 0; i < tCount; i++)
        {

            string parts[4];
            splitLine(tlines[i], parts, 4);

            if (strint(parts[0]) == tPid)
                parts[3] = "true";

            tfout << parts[0]  <<"#" << parts[1] << "#" << parts[2] << "#" << parts[3] << endl;
        }

        tfout.close();

        delete[] tlines;

        cout << "Payment updated. Rs."<< totalUnpaid << " deducted. Remaining balance: " << bal - totalUnpaid << endl;


}

void generateBill()
{
    int tPid;
    cout << endl<<"Enter Patient ID for bill: "; cin >> tPid;
    double total = 0.0;
    bool anyBill = false ;
     
    cout << endl<<"========== Bill for Patient " << tPid << " ==========" << endl;

    ifstream fin("treatments.txt");
    string line;
    while (getline(fin, line))
    {
        if (line.length() == 0) 
            continue;

        string parts[4];
        splitLine(line, parts, 4);
        if ( strint(parts[0]) == tPid)
        {
            cout << "Description : " << parts[1] << endl;
            cout << "Cost        : " << parts[2] << endl;
            cout << "Paid        : " << parts[3] << endl;
            cout << "----" << endl;
            total += stringToDouble(parts[2]);
            anyBill = true;
        }

    }
    fin.close();


    if (anyBill == false)
    {
        cout << "No treatments found for this patient." << endl;
        return;
    }

    cout << "Total Treatment Cost: " << total << endl;

    ifstream afin("appointments.txt");
    while (getline(afin, line))
    {
        if (line.length() == 0) 
         continue;

        string parts[4];
        splitLine(line, parts, 4);
        if (strint(parts[0]) == tPid)
        {

            int dCount = 0;
            Doctor* doctors = loadDoctors(dCount);
            for (int i = 0; i < dCount; i++)
            {
                if (doctors[i].getDocId() == strint(parts[1]))
                {
                    cout << "Doctor : " << doctors[i].getName() << endl;
                    break;
                }
            }

            delete[] doctors;
            break;

        }

    }

    afin.close();
}


void searchPatientsByPatID()
{
    int searchId;

    cout << endl<<"Enter Patient ID : " ;
    cin >>searchId;

    int count = 0;
    Patient*  patients = loadPatients(count);
    bool found = false;


    for (int i = 0; i < count; i++)
    {
        if (patients[i].getpatID() == searchId)
        {
            found = true;
            cout <<endl <<"Patient Found:" << endl;

            cout << "ID      : " << patients[i].getpatID() << endl;
            cout << "Name    : " << patients[i].getName() << endl;
            cout << "Age     : " << patients[i].getAge() << endl;
            cout << "Gender  : " << patients[i].getgen() << endl;
            cout << "Contact : " << patients[i].getContact() << endl;
            cout << "Balance : " << patients[i].getbal() << endl;

        }
    }
    if (found == false)
    {
        cout << "No patient found with ID " << searchId << endl;
    }
    delete[] patients;
}

void searchPatientByName()
{
    string searchName;
    cin.ignore();

    cout << endl<<"Enter Patient Name to search: ";
    getline(cin, searchName);

    int count = 0;
    Patient* patients = loadPatients(count);
    bool found = false;
    for (int i = 0; i < count; i++)
    {
        if (patients[i].getName() == searchName)
        {
            found = true;
            cout <<endl<< "Patient Found:" << endl;
            cout << "ID      : " << patients[i].getpatID() << endl;
            cout << "Name    : " << patients[i].getName() << endl;
            cout << "Gender  : " << patients[i].getgen() << endl;
            cout << "Contact : " << patients[i].getContact() << endl;
        }
    }
    if (found == false)
    {
        cout << "No patient found with name: " << searchName << endl;
    }
    delete[] patients;
}

void searchDoctorByspec()
{
    string spec;

    cin.ignore();
    cout <<endl<< "Enter Specialty to search: ";
    getline(cin, spec);


    int count = 0;
    Doctor* doctors = loadDoctors(count);

    bool found = false;
    for (int i = 0; i < count; i++)
    {
        if (doctors[i].getspec() == spec)
        {
            found = true;
            cout <<endl<< "Doctor Found:" << endl;
            cout << "ID    : " << doctors[i].getDocId() << endl;
            cout << "Name  : " << doctors[i].getName() << endl;
            cout << "Specialty  : " << doctors[i].getspec() << endl;
            cout << "Experience : " << doctors[i].getexp() << " years" << endl;

        }
    }

    if (found == false)
    {
        cout << "No doctor found with Specialty: " << spec << endl;
    }
    delete[] doctors;

}

void searchDoctorByID()
{   
    int searchId;

    cout<<"Enter Doctor ID: "  ;
    cin>> searchId;

    int count =0;
    Doctor * doctors = loadDoctors(count);
    
    bool found = false;
    for (int i =0; i < count ; i++)
    {
        if (doctors[i].getDocId() == searchId)
        {
            found = true;
            cout <<endl<< "Doctor Found:" << endl;
            cout << "ID    : " << doctors[i].getDocId() << endl;
            cout << "Name  : " << doctors[i].getName() << endl;
            cout << "Specialty  : " << doctors[i].getspec() << endl;
            cout << "Experience : " << doctors[i].getexp() << " years" << endl;

        }
        
    }
    
    if (found == false)
    {
        cout << "No doctor found with ID: " << searchId << endl;
    }
    delete[] doctors;


}



void viewTreatmentsByDoctor()
{
    int docId;

    cout << endl << "Enter Doctor ID: "; 
    cin >> docId;


    ifstream afin("appointments.txt");
    string line;

    bool anyFound = false;


    cout << "===== Treatments by Doctor " << docId << " =====" << endl;

    while (getline(afin, line))
    {
        if (line.length() == 0) 
        continue;

        string aparts[4];
        splitLine(line, aparts, 4);
        if (strint(aparts[1]) == docId)
        {
            int pid = strint(aparts[0]);
            ifstream tfin("treatments.txt");
            string tline;

            while (getline(tfin, tline))
            {
                if (tline.length() == 0) 
                continue;

                string tparts[4];
                splitLine(tline, tparts, 4);

                if (strint(tparts[0]) == pid)
                {
                    cout << "Patient ID  : " << tparts[0] << endl;
                    cout << "Description : " << tparts[1] << endl;
                    cout << "Cost        : " << tparts[2] << endl;
                    cout << "Paid        : " << tparts[3] << endl;
                    cout << "----------------------------------" << endl;
                    anyFound = true;

                }

            }
            tfin.close();
        }
    }
    afin.close();
    if (anyFound == false)
    {
        cout << "No treatments found for Doctor ID " << docId << endl;
    }
}
// bro this is just the samw as the display all treatemnts 
void viewWeeklySchedule()
{

    int did;
    cout <<endl<< "Enter Doctor ID: ";
    cin >> did;
    cin.ignore();


    // find doctor name
    int dCount =0;
    Doctor* doctors = loadDoctors(dCount);
    string dName = "Unknown";

    for (int i=0; i<dCount; i++)
    {
        if (doctors[i].getDocId() == did)
        {
            dName = doctors[i].getName();
            break;
        }
    }

    delete[] doctors;


    cout <<endl<< "=== Weekly Schedule: " << dName << " ===" <<endl;
    cout << left<< setw(14) << "Date |"<< setw(16) << "Time |"<< "Patient ID |0" <<endl;
    cout << string(44, '-') <<endl;


    int aCount =0;
    string* lines = readlines("appointments.txt", aCount);
    bool any = false;

    for (int i=0; i<aCount; i++)
    {
        string parts[4];
        splitLine(lines[i], parts, 4);

        if ( strint(parts[1]) == did )
        {
            cout << left<< setw(14) << parts[2] << setw(16) << parts[3]<< parts[0] <<endl;
            any = true;
        }

    }

    delete[] lines;

    if (any == false)
        cout << "No appointments found for this doctor." <<endl;

}


void patientMenu()
{
    int choice;
    do
    {
        cout <<endl<< "--- Patient Management ---" << endl;
        cout << "1. Add Patient" << endl;
        cout << "2. Update Patient" << endl;
        cout << "3. Delete Patient" << endl;
        cout << "4. View Patients" << endl;
        cout << "0. Back" << endl;


        cout << "Enter choice: "; 
        cin >> choice;

        if (choice == 1) 
            addPatient();
        else if (choice == 2) 
            updatePatient();
        else if (choice == 3) 
            deletePatient();
        else if (choice == 4) 
            viewPatients();


    } while (choice != 0);
}

void doctorMenu()
{
    int choice;
    do
    {
        cout <<endl<< "--- Doctor Management ---" << endl;
        cout << "1. Add Doctor" << endl;
        cout << "2. Update Doctor" << endl;
        cout << "3. Delete Doctor" << endl;
        cout << "4. View Doctors" << endl;
        cout << "5. Sort by Experience" << endl;
        cout << "0. Back" << endl;


        cout << "Enter choice: "; 
        cin >> choice;

        if (choice == 1) 
        addDoctor();

        else if (choice == 2) 
            updateDoctor();

        else if (choice == 3) 
            deleteDoctor();

        else if (choice == 4) 
            viewDoctors();

        else if (choice == 5) 
            sortDoctorsByexp();


    } while (choice != 0);
}

void appointmentMenu()
{
    int choice;
    do
    {
        cout << endl<<"--- Appointments ---" << endl;
        cout << "1. Schedule Appointment" << endl;
        cout << "2. View Appointments" << endl;
        cout << "3. Cancel Appointment" << endl;
        cout << "0. Back" << endl;
        cout << "Enter choice: "; 
        cin >> choice;

        if (choice == 1)
        {
            char bonus;
            cout<<"Run bonus check ? (y/n) : ";
            cin>> bonus;

            if (bonus == 'y')
            {
                bonuscheck();
            }
            else scheduleAppointment();
        }
             
        else if (choice == 2) 
            viewAppointments();
        else if (choice == 3) 
            cancelAppointment();

    } 
    while (choice != 0);

}

void treatmentMenu()
{
    int choice;
    do
    {
        cout <<endl<< "--- Treatments & Billing ---" << endl;
        cout << "1. Add Treatment" << endl;
        cout << "2. View Treatments" << endl;
        cout << "3. Update Payment Status" << endl;
        cout << "4. Generate Bill" << endl;
        cout << "0. Back" << endl;
        cout << "Enter choice: "; 
            cin >> choice;
        
        if (choice == 1)
            addTreatment();

        else if (choice == 2) 
            viewTreatments();
        else if (choice == 3) 
            updatePayment();
        else if (choice == 4) 
            generateBill();


    } 
    
    while (choice != 0);

}

void searchMenu()
{
    int choice;
    do
    {
        cout << endl<< "--- Search / Reports ---" << endl;
        cout << "1. Search Patient by ID" << endl;
        cout << "2. Search Patient by Name" << endl;
        cout << "3. Search Doctor by ID" << endl;
        cout << "4. Search Doctor by Specialty" << endl;
        cout << "5. View Treatments by Doctor" << endl;
        cout << "6. Generate Bill (Report)" << endl;
        cout << "7. Sort Doctors by Experience" << endl;
        cout << "8. Sort Doctors by ID" << endl;
        cout << "9. Doctors Weekley Schdule" << endl;

        cout << "0. Back" << endl;


        cout << "Enter choice: "; 
            cin >> choice;

        if (choice == 1) 
            searchPatientsByPatID();

        else if (choice == 2) 
            searchPatientByName();

        else if (choice == 3) 
            searchDoctorByID();

        else if (choice == 4) 
            searchDoctorByspec();

        else if (choice == 5) 
            viewTreatmentsByDoctor();

        else if (choice == 6) 
            generateBill();

        else if (choice == 7)  
            sortDoctorsByexp();

        else if (choice == 8)  
            sortDoctorsByID();

        else if (choice == 9)  
            viewWeeklySchedule();            

    } 
    while (choice != 0);

}

int main()
{
    cout << "Rayan 6159 C" << endl;
    cout << "Nafayh 6180 C" << endl << endl;

    cleanFile();


    bool login;
    string storedId = "123";
    string storedPwd = "pass123" ;
    string uId;
    string uPwd;

    cout << endl<< "=========================================" << endl;
    cout << "        HOSPITAL MANAGEMENT SYSTEM       " << endl;
    cout << "=========================================" << endl;


    cout << "Please login as Employee" << endl;
    cout << "Enter Employee ID : "; 
    getline(cin, uId);

    cout << "Enter Password    : "; 
    getline(cin, uPwd);

    if (uId == storedId && uPwd == storedPwd){

        cout <<endl<< "Login Successful!" << endl;
        login = true;
    }
    else{
        cout << "Invalid credentials. Access denied." << endl;
        login = false;
        return 0;
    }


    int choice;
    do
    {

        cout << endl <<"================ Main Menu ================" << endl;
        cout << "1. Patient Management" << endl;
        cout << "2. Doctor Management" << endl;
        cout << "3. Appointments" << endl;
        cout << "4. Treatments & Billing" << endl;
        cout << "5. Search / Reports" << endl;
        cout << "6. Exit" << endl;


        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) 
            patientMenu();

        else if (choice == 2) 
            doctorMenu();

        else if (choice == 3) 
            appointmentMenu();

        else if (choice == 4) 
            treatmentMenu();

        else if (choice == 5) 
            searchMenu();

        else if (choice == 6) 
            cout << "Exiting. Goodbye!" << endl;
        
        else cout << "Invalid choice. Try again." << endl;

    } 
    while (choice != 6);


    
    return 0;
}
/*
If youve reached this far down firstly we salute you it took us sm time todo this.
secondly this was an effort over 2 weeks with surggery in N's family and a 100 issues for R
If you like the code let anyone of us know
agar suggestions hain tou also luk :) -N & R
*/
