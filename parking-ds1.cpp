#include <iostream>
using namespace std;

// One vehicle is one node of the linked list
struct Vehicle
{
    int id;
    string plate;
    string owner;
    string type;
    bool parked;
    int entryDay;
    Vehicle* next;
};

Vehicle* head = NULL;

// This function adds a new vehicle at the end of the list
void addVehicle()
{
    Vehicle* newVehicle = new Vehicle();
    cout << "Enter vehicle ID: ";
    cin >> newVehicle->id;
    cout << "Enter plate number (one word, e.g. ABC-123): ";
    cin >> newVehicle->plate;
    cout << "Enter owner name (one word): ";
    cin >> newVehicle->owner;
    cout << "Enter vehicle type (one word, e.g. Car): ";
    cin >> newVehicle->type;
    newVehicle->parked = false;
    newVehicle->entryDay = 0;
    newVehicle->next = NULL;

    if (head == NULL)
    {
        head = newVehicle;
    }
    else
    {
        Vehicle* temp = head;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = newVehicle;
    }
    cout << "Vehicle added." << endl;
}

// This function shows all vehicles in the parking
void showAllVehicles()
{
    if (head == NULL)
    {
        cout << "No vehicles in the parking yet." << endl;
    }
    else
    {
        Vehicle* temp = head;
        while (temp != NULL)
        {
            cout << temp->id << " | " << temp->plate << " | " << temp->owner << " | " << temp->type << " | ";
            if (temp->parked == true)
            {
                cout << "Parked (day " << temp->entryDay << ")";
            }
            else
            {
                cout << "Not Parked";
            }
            cout << endl;
            temp = temp->next;
        }
    }
}

// This function finds a vehicle by its ID and shows its details
// It returns the pointer to the vehicle if found, otherwise it returns NULL
Vehicle* findVehicle(int searchId)
{
    Vehicle* temp = head;
    while (temp != NULL)
    {
        if (temp->id == searchId)
        {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

// This function searches for a vehicle by ID and shows its details
void searchVehicle()
{
    int searchId;
    cout << "Enter vehicle ID to search: ";
    cin >> searchId;

    Vehicle* found = findVehicle(searchId);

    if (found == NULL)
    {
        cout << "Vehicle not found." << endl;
    }
    else
    {
        cout << "Vehicle found:" << endl;
        cout << "ID: " << found->id << endl;
        cout << "Plate: " << found->plate << endl;
        cout << "Owner: " << found->owner << endl;
        cout << "Type: " << found->type << endl;
        if (found->parked == true)
        {
            cout << "Status: Parked (day " << found->entryDay << ")" << endl;
        }
        else
        {
            cout << "Status: Not Parked" << endl;
        }
    }
}

// This function marks a vehicle as entered (parked) and saves the entry day
void vehicleEntry()
{
    int searchId;
    cout << "Enter vehicle ID for entry: ";
    cin >> searchId;

    Vehicle* found = findVehicle(searchId);

    if (found == NULL)
    {
        cout << "Vehicle not found." << endl;
    }
    else
    {
        if (found->parked == true)
        {
            cout << "This vehicle is already parked (day " << found->entryDay << ")." << endl;
        }
        else
        {
            int currentDay;
            cout << "Enter today's day number: ";
            cin >> currentDay;
            found->parked = true;
            found->entryDay = currentDay;
            cout << "Vehicle entered. First day is free." << endl;
        }
    }
}

// This function marks a vehicle as exited and calculates the parking fee
// Fee rule: first day is free, then Rs 100 per extra day
void vehicleExit()
{
    int searchId;
    cout << "Enter vehicle ID for exit: ";
    cin >> searchId;

    Vehicle* found = findVehicle(searchId);

    if (found == NULL)
    {
        cout << "Vehicle not found." << endl;
    }
    else
    {
        if (found->parked == false)
        {
            cout << "This vehicle is not parked, so there is nothing to exit." << endl;
        }
        else
        {
            int exitDay;
            cout << "Enter today's day number: ";
            cin >> exitDay;

            int daysParked = exitDay - found->entryDay;
            int fee = 0;

            if (daysParked > 1)
            {
                int extraDays = daysParked - 1;
                fee = extraDays * 100;
            }
            else
            {
                fee = 0;
            }

            found->parked = false;
            found->entryDay = 0;

            cout << "Vehicle exited." << endl;
            cout << "Days parked: " << daysParked << endl;
            if (fee == 0)
            {
                cout << "No fee. Exited within the free day." << endl;
            }
            else
            {
                cout << "Fee: Rs " << fee << endl;
            }
        }
    }
}

// This function deletes a vehicle from the list by its ID
void deleteVehicle()
{
    int searchId;
    cout << "Enter vehicle ID to delete: ";
    cin >> searchId;

    if (head == NULL)
    {
        cout << "No vehicles in the parking yet." << endl;
    }
    else
    {
        Vehicle* temp = head;
        Vehicle* previous = NULL;

        while (temp != NULL)
        {
            if (temp->id == searchId)
            {
                break;
            }
            previous = temp;
            temp = temp->next;
        }

        if (temp == NULL)
        {
            cout << "Vehicle not found." << endl;
        }
        else
        {
            if (previous == NULL)
            {
                head = temp->next;
            }
            else
            {
                previous->next = temp->next;
            }
            delete temp;
            cout << "Vehicle deleted." << endl;
        }
    }
}

// This function counts how many vehicles are in the parking
void countVehicles()
{
    int count = 0;
    Vehicle* temp = head;

    while (temp != NULL)
    {
        count = count + 1;
        temp = temp->next;
    }

    cout << "Total vehicles in the parking: " << count << endl;
}

int main()
{
    int choice;
    do
    {
        cout << endl;
        cout << "===== PARKING SYSTEM =====" << endl;
        cout << "1. Add Vehicle" << endl;
        cout << "2. Show All Vehicles" << endl;
        cout << "3. Search Vehicle" << endl;
        cout << "4. Vehicle Entry" << endl;
        cout << "5. Vehicle Exit (with Fee)" << endl;
        cout << "6. Delete Vehicle" << endl;
        cout << "7. Count Vehicles" << endl;
        cout << "8. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                addVehicle();
                break;
            case 2:
                showAllVehicles();
                break;
            case 3:
                searchVehicle();
                break;
            case 4:
                vehicleEntry();
                break;
            case 5:
                vehicleExit();
                break;
            case 6:
                deleteVehicle();
                break;
            case 7:
                countVehicles();
                break;
            case 8:
                cout << "Goodbye." << endl;
                break;
            default:
                cout << "Invalid choice. Try again." << endl;
        }
    } while (choice != 8);

    return 0;
}
