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
    string filename = "lab-37-data-4.txt";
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
    }
    else //Otherwise print an error message
        cout << "ERROR: File " << filename << " not found! Resorting to empty values." << endl;

    //Set up the menu
    int choice = 0;
    string str;
    //Print a welcoming message
    cout << endl; //Leave extra space
    for (int i = 0; i < 30; i++) cout << "-"; //Print barrier
    cout << endl << "Welcome to the Hash Table Project by Eric!" << endl;
    for (int i = 0; i < 30; i++) cout << "-"; //Print second barrier
    cout << endl; //Leave extra space
    //If the choice isn't equal to 5, loop as usual
    while (choice != 6)
    {
        //Reset the count variable
        count = 0;
        
        //Print the menu
        cout << "[1] Print first 100 entries\n[2] Search key\n[3] Add key";
        cout << "\n[4] Remove key\n[5] Modify key\n[6] Exit" << endl;
        cout << "Choice --> ";
        cin >> choice;
        cin.ignore(1000, 10);

        //Start the switch statements; that's where the choices will take into effect
        switch (choice)
        {
            case 1: //Print entries
            {
                //Print the first 100 elements
                cout << "Printing the first 100 elements..." << endl << endl;
                for (const auto & i: hash_table) {
                    //If the count is bigger than 100, quit the loop
                    if (++count > 100) break;
                    //Print the index by using i.first
                    cout << "Index " << i.first << ": ";
                    //Also print the contents by using i.second and a for loop
                    for (const auto & j: i.second)
                        cout << j << " ";
                    //Leave some extra space
                    cout << endl;
                }
                break;
            }
            case 2: //Search
            {
                //Ask the user to search up the value
                cout << "Which key would you like to search up?\nChoice --> ";
                getline(cin, str);

                //Use .find() to find the hash table value
                int ind = gen_hash_index(str);
                auto it = hash_table.find(ind);

                //Go through the whole hash table to find the value
                if (it != hash_table.end())
                {
                    //Another loop to go through the hash table's elements.
                    for (const auto& key : it->second)
                    {
                        //If the same key is found, print a message that it has been found.
                        if (key == str)
                            cout << "Found key " << str << " at hash value " << ind << "." << endl;
                    }
                }
                else //Otherwise print a message that it has not been found.
                    cout << "Key " << str << " not found." << endl;
                break;
            }

            case 3: //Add
            {
                //Ask the user to enter the key
                cout << "Enter your key of choice --> ";
                getline(cin, str);
                //Define the hash table index and add it to the table
                int ind = gen_hash_index(str);
                hash_table[ind].push_back(str);
                //Print a message
                cout << "Added " << str << " to " << ind << "." << endl;
                break;
            }

            case 4: //Remove
            {
                //Ask the user to remove the value
                cout << "Which key would you like to remove?\nChoice --> ";
                getline(cin, str);

                //Use .find() to find the hash table value
                int ind = gen_hash_index(str);
                auto it = hash_table.find(ind);

                //Go through the whole hash table to find the value
                if (it != hash_table.end())
                {
                    auto& key = it->second;
                    //Go through the entire list to find the element
                    for (auto list = key.begin(); list != key.end(); list++)
                    {
                        //If the same key is found, print a message that it has been found.
                        if (*list == str)
                        {
                            key.erase(list);
                            //If the entire key is empty, remove the key entirely.
                            if (key.empty())
                                hash_table.erase(it);
                            //Print the message for confirmation
                            cout << "Key " << str << " deleted from index " << ind << "." << endl;
                            //Use break to exit out of the loop
                            break;
                        }
                    }
                }
                else //Otherwise print a message that it has not been found.
                    cout << "Key " << str << " not found." << endl;
                break;
            }

            case 5: //Modify
            {
                //Ask the user to remove the value
                cout << "Which key would you like to modify?\nChoice --> ";
                getline(cin, str);

                //Use .find() to find the hash table value
                int ind = gen_hash_index(str);
                auto it = hash_table.find(ind);

                //Go through the whole hash table to find the value
                if (it != hash_table.end())
                {
                    auto& key = it->second;
                    //Go through the entire list to find the element
                    for (auto list = key.begin(); list != key.end(); list++)
                    {
                        //If the same key is found, print a message that it has been found.
                        if (*list == str)
                        {
                            key.erase(list);
                            //If the entire key is empty, remove the key entirely.
                            if (key.empty())
                                hash_table.erase(it);
                            
                            //Ask the user to enter the key
                            cout << "Enter your modified key of choice --> ";
                            //Define str2
                            string str2;
                            getline(cin, str2);
                            //Define the hash table index and add it to the table
                            int ind = gen_hash_index(str2);
                            hash_table[ind].push_back(str2);
                            //Print a message
                            cout << "Added " << str << " to " << str2 << " relocated at index " << ind << "." << endl;
                            break;
                        }
                    }
                }
                else //Otherwise print a message that it has not been found.
                    cout << "Key " << str << " not found." << endl;
                break;
            }

            case 6: //Exit
                //If exiting, print out a goodbye message
                cout << endl << "Hope you had fun!" << endl;
                break;
        }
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