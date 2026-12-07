//COMSC-210 | Lab 37 | Eric-Giulio Hedes
#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <list>
using namespace std;

//Function prototypes
int gen_hash_index(string val, bool canPrint = false);

//Start of main()
int main()
{
    //Initialize the primary values
    map<int, list<string>> hash_table;
    string dataLine;
    int count = 0;
    //Open "lab-37-data-3.txt" by using ifstream
    string filename = "lab-37-data-3.txt";
    ifstream data(filename);
    
    //Check if the data exists
    if (data.good())
    {
        //And do a while loop to add up all of the data sums
        while (getline(data, dataLine))
        {
            //the index will be based on the hash index of the data line
            int ind = gen_hash_index(dataLine);
            hash_table[ind].push_back(dataLine);
        }
        
        //Close the file
        data.close();

        //Print the first 100 elements
        cout << "Printing the first 100 elements..." << endl << endl;
        for (const auto& i : hash_table)
        {
            //If the count is bigger than 100, quit the loop
            if (++count > 100) break;
            //Print the index by using i.first
            cout << "Index " << i.first << ": ";
            //Also print the contents by using i.second and a for loop
            for (const auto& j : i.second)
                cout << j << " ";
            //Leave some extra space
            cout << endl;
        }

        //Set up the menu
        int choice = 0;
        string str;
        //Print a welcoming message
        cout << endl;
        for (int i = 0; i < 30; i++) cout << "-";
        cout << endl << "Welcome to the Hash Table Project by Eric!" << endl;
        //If the choice isn't equal to 5, loop as usual
        while (choice != 5)
        {
            //Print the menu
            cout << "[1] Search key\n[2] Add key\n[3] Remove key\n[4] Modify key\n[5] Exit" << endl;
            cout << "Choice --> ";
            cin >> choice;
            cin.ignore(1000, 10);

            //Start the switch statements; that's where the choices will take into effect
            switch (choice)
            {
                case 1: //Search
                {
                    cout << "Which key would you like to search up?\nChoice --> ";
                    getline(cin, str);

                    int ind = gen_hash_index(str);
                    auto it = hash_table.find(ind);

                    if (it != hash_table.end())
                    {
                        for (const auto& key : it->second)
                        {
                            if (key == str)
                                cout << "Found key " << str << " at hash value " << ind << "." << endl;
                        }
                    }
                    else
                        cout << "Key " << str << " not found." << endl;
                    break;
                }
            }
        }
    }
    else //Otherwise print an error message
    {
        cout << "ERROR: File " << filename << " not found!" << endl;
        return 1;
    }

    return 0;
}

//Define sum_ascii()
int gen_hash_index(string val, bool canPrint)
{
    //Define sum, which will be used for returning
    int sum = 0;
    //Use a C++11 loop to add up all of the characters into the sum :V
    for (char i : val)
        sum += i;
    //Also print it I guess
    if (canPrint) cout << sum << endl;
    //Return the sum
    return sum;
}