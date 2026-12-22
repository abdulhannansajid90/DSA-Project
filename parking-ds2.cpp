#include <iostream>
using namespace std;

// One vehicle is one node of the binary search tree
// The vehicle ID is the key: smaller ID goes to the left, bigger ID goes to the right
struct Vehicle
{
    int id;
    string plate;
    string owner;
    string type;
    bool parked;
    int entryDay;
    Vehicle* left;
    Vehicle* right;
};

Vehicle* root = NULL;

// This function places a new vehicle in the tree at the correct place
// It follows the rule: smaller ID goes left, bigger ID goes right
Vehicle* insertNode(Vehicle* node, Vehicle* newVehicle)
{
    if (node == NULL)
    {
        return newVehicle;
    }
    else
    {
        if (newVehicle->id < node->id)
        {
            node->left = insertNode(node->left, newVehicle);
        }
        else
        {
            if (newVehicle->id > node->id)
            {
                node->right = insertNode(node->right, newVehicle);
            }
            else
            {
                cout << "A vehicle with this ID already exists." << endl;
                delete newVehicle;
            }
        }
        return node;
    }
}

// This function adds a new vehicle to the tree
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
    newVehicle->left = NULL;
    newVehicle->right = NULL;

    root = insertNode(root, newVehicle);
    cout << "Vehicle added." << endl;
}

// This function shows one vehicle in one line
void showOneVehicle(Vehicle* vehicle)
{
    cout << vehicle->id << " | " << vehicle->plate << " | " << vehicle->owner << " | " << vehicle->type << " | ";
    if (vehicle->parked == true)
    {
        cout << "Parked (day " << vehicle->entryDay << ")";
    }
    else
    {
        cout << "Not Parked";
    }
    cout << endl;
}

// This function visits the tree in order: left, then node, then right
// Inorder visit shows the vehicles in sorted order of ID
void showInOrder(Vehicle* node)
{
    if (node == NULL)
    {
        return;
    }
    else
    {
        showInOrder(node->left);
        showOneVehicle(node);
        showInOrder(node->right);
    }
}

// This function shows all vehicles in the parking, in sorted order of ID
void showAllVehicles()
{
    if (root == NULL)
    {
        cout << "No vehicles in the parking yet." << endl;
    }
    else
    {
        showInOrder(root);
    }
}

// This function finds a vehicle by its ID using the tree rule
// It returns the pointer to the vehicle if found, otherwise it returns NULL
Vehicle* findVehicle(Vehicle* node, int searchId)
{
    if (node == NULL)
    {
        return NULL;
    }
    else
    {
        if (searchId == node->id)
        {
            return node;
        }
        else
        {
            if (searchId < node->id)
            {
                return findVehicle(node->left, searchId);
            }
            else
            {
                return findVehicle(node->right, searchId);
            }
        }
    }
}

// This function searches for a vehicle by ID and shows its details
void searchVehicle()
{
    int searchId;
    cout << "Enter vehicle ID to search: ";
    cin >> searchId;

    Vehicle* found = findVehicle(root, searchId);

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

    Vehicle* found = findVehicle(root, searchId);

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

    Vehicle* found = findVehicle(root, searchId);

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

// This function finds the smallest vehicle in a tree
// The smallest ID is the leftmost node, so we keep going left
Vehicle* findSmallest(Vehicle* node)
{
    Vehicle* temp = node;
    while (temp->left != NULL)
    {
        temp = temp->left;
    }
    return temp;
}

// This function deletes a vehicle from the tree by its ID
// Three cases: no child (just remove it), one child (replace it with the child),
// two children (replace it with the smallest vehicle from its right side)
Vehicle* deleteNode(Vehicle* node, int searchId)
{
    if (node == NULL)
    {
        return NULL;
    }
    else
    {
        if (searchId < node->id)
        {
            node->left = deleteNode(node->left, searchId);
        }
        else
        {
            if (searchId > node->id)
            {
                node->right = deleteNode(node->right, searchId);
            }
            else
            {
                if (node->left == NULL)
                {
                    Vehicle* temp = node->right;
                    delete node;
                    return temp;
                }
                else
                {
                    if (node->right == NULL)
                    {
                        Vehicle* temp = node->left;
                        delete node;
                        return temp;
                    }
                    else
                    {
                        Vehicle* smallest = findSmallest(node->right);
                        node->id = smallest->id;
                        node->plate = smallest->plate;
                        node->owner = smallest->owner;
                        node->type = smallest->type;
                        node->parked = smallest->parked;
                        node->entryDay = smallest->entryDay;
                        node->right = deleteNode(node->right, smallest->id);
                    }
                }
            }
        }
        return node;
    }
}

// This function deletes a vehicle by its ID
void deleteVehicle()
{
    int searchId;
    cout << "Enter vehicle ID to delete: ";
    cin >> searchId;

    if (root == NULL)
    {
        cout << "No vehicles in the parking yet." << endl;
    }
    else
    {
        Vehicle* found = findVehicle(root, searchId);
        if (found == NULL)
        {
            cout << "Vehicle not found." << endl;
        }
        else
        {
            root = deleteNode(root, searchId);
            cout << "Vehicle deleted." << endl;
        }
    }
}

// This function counts how many vehicles are in the tree
int countNodes(Vehicle* node)
{
    if (node == NULL)
    {
        return 0;
    }
    else
    {
        int leftCount = countNodes(node->left);
        int rightCount = countNodes(node->right);
        int total = leftCount + rightCount + 1;
        return total;
    }
}

// This function counts how many vehicles are in the parking
void countVehicles()
{
    int count = countNodes(root);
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
