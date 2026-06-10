#include <iostream>
#include <queue>
#include <stack>
#include <fstream>
using namespace std;

const int MAX_SLOTS = 5;

// ================= Vehicle class =================

class Vehicle
{
public:
    string vehicleNumber;
    string ownerName;
    string vehicleType;
    int slotNumber;
    int entryTime;

    Vehicle()
    {
        vehicleNumber = "";
        ownerName = "";
        vehicleType = "";
        slotNumber = -1;
        entryTime = 0;
    }
};

// ================= Linked list node =================

class Node
{
public:
    Vehicle data;
    Node* next;

    Node(Vehicle v)
    {
        data = v;
        next = NULL;
    }
};

// ================= Parking system =================

class ParkingSystem
{
private:

    // ARRAY
    Vehicle parkingSlots[MAX_SLOTS];
    bool occupied[MAX_SLOTS];

    // QUEUE
    queue<Vehicle> waitingQueue;

    // STACK
    stack<Vehicle> removedHistory;

    // LINKED LIST
    Node* head;

public:

    // ================= constructor =================

    ParkingSystem()
    {
        for (int i = 0; i < MAX_SLOTS; i++)
        {
            occupied[i] = false;
        }

        head = NULL;
    }

    // ================= Add to linked list =================

    void addVehicleRecord(Vehicle v)
    {
        Node* newNode = new Node(v);

        if (head == NULL)
        {
            head = newNode;
        }
        else
        {
            Node* temp = head;

            while (temp->next != NULL)
            {
                temp = temp->next;
            }

            temp->next = newNode;
        }
    }

    // ================= DELETE FROM LINKED LIST =================

    void deleteVehicleRecord(string number)
    {
        if (head == NULL)
        {
            return;
        }

        // Delete first node
        if (head->data.vehicleNumber == number)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
            return;
        }

        Node* current = head;
        Node* previous = NULL;

        while (current != NULL &&
               current->data.vehicleNumber != number)
        {
            previous = current;
            current = current->next;
        }

        if (current != NULL)
        {
            previous->next = current->next;
            delete current;
        }
    }

    // ================= DISPLAY LINKED LIST =================

    void displayVehicleRecords()
    {
        if (head == NULL)
        {
            cout << "\nNo Vehicle Records Found.\n";
            return;
        }

        Node* temp = head;

        cout << "\n===== VEHICLE RECORDS =====\n";

        while (temp != NULL)
        {
            cout << "\nVehicle Number: "
                 << temp->data.vehicleNumber;

            cout << "\nOwner Name: "
                 << temp->data.ownerName;

            cout << "\nVehicle Type: "
                 << temp->data.vehicleType;

            cout << "\nSlot Number: "
                 << temp->data.slotNumber + 1;

            cout << "\n";

            temp = temp->next;
        }
    }

    // ================= FIND EMPTY SLOT =================

    int findEmptySlot()
    {
        for (int i = 0; i < MAX_SLOTS; i++)
        {
            if (!occupied[i])
            {
                return i;
            }
        }

        return -1;
    }

    // ================= PARK VEHICLE =================

    void parkVehicle()
    {
        Vehicle v;

        cout << "\nEnter Vehicle Number: ";
        cin >> v.vehicleNumber;

        cout << "Enter Owner Name: ";
        cin >> v.ownerName;

        cout << "Enter Vehicle Type (Car/Bike): ";
        cin >> v.vehicleType;

        cout << "Enter Entry Time: ";
        cin >> v.entryTime;

        int slot = findEmptySlot();

        if (slot != -1)
        {
            v.slotNumber = slot;

            parkingSlots[slot] = v;
            occupied[slot] = true;

            // Add into linked list
            addVehicleRecord(v);

            cout << "\nVehicle Parked Successfully!";
            cout << "\nAllocated Slot: "
                 << slot + 1 << endl;
        }
        else
        {
            waitingQueue.push(v);

            cout << "\nParking Full!";
            cout << "\nVehicle Added to Waiting Queue.\n";
        }
    }

    // ================= CALCULATE FEE =================

    int calculateFee(Vehicle v, int exitTime)
    {
        int hours = exitTime - v.entryTime;

        if (hours <= 0)
        {
            hours = 1;
        }

        if (v.vehicleType == "Car" ||
            v.vehicleType == "car")
        {
            return hours * 50;
        }
        else
        {
            return hours * 20;
        }
    }

    // ================= REMOVE VEHICLE =================

    void removeVehicle()
    {
        string number;
        int exitTime;

        cout << "\nEnter Vehicle Number to Remove: ";
        cin >> number;

        for (int i = 0; i < MAX_SLOTS; i++)
        {
            if (occupied[i] &&
                parkingSlots[i].vehicleNumber == number)
            {
                cout << "Enter Exit Time: ";
                cin >> exitTime;

                int fee =
                    calculateFee(parkingSlots[i],
                                 exitTime);

                cout << "\nVehicle Removed Successfully!";

                cout << "\nParking Fee: Rs "
                     << fee << endl;

                // STACK
                removedHistory.push(parkingSlots[i]);

                // LINKED LIST DELETE
                deleteVehicleRecord(number);

                occupied[i] = false;

                // QUEUE
                if (!waitingQueue.empty())
                {
                    Vehicle next =
                        waitingQueue.front();

                    waitingQueue.pop();

                    next.slotNumber = i;

                    parkingSlots[i] = next;
                    occupied[i] = true;

                    addVehicleRecord(next);

                    cout << "\nWaiting Vehicle Assigned ";
                    cout << "to Slot "
                         << i + 1 << endl;
                }

                return;
            }
        }

        cout << "\nVehicle Not Found!\n";
    }

    // ================= SEARCH VEHICLE =================

    void searchVehicle()
    {
        string number;

        cout << "\nEnter Vehicle Number: ";
        cin >> number;

        Node* temp = head;

        while (temp != NULL)
        {
            if (temp->data.vehicleNumber == number)
            {
                cout << "\nVehicle Found!\n";

                cout << "Owner Name: "
                     << temp->data.ownerName
                     << endl;

                cout << "Vehicle Type: "
                     << temp->data.vehicleType
                     << endl;

                cout << "Slot Number: "
                     << temp->data.slotNumber + 1
                     << endl;

                return;
            }

            temp = temp->next;
        }

        cout << "\nVehicle Not Found!\n";
    }

    // ================= DISPLAY PARKING =================

    void displayParkingStatus()
    {
        cout << "\n===== PARKING STATUS =====\n";

        for (int i = 0; i < MAX_SLOTS; i++)
        {
            cout << "\nSlot "
                 << i + 1
                 << ": ";

            if (occupied[i])
            {
                cout << "Occupied";

                cout << "\nVehicle Number: "
                     << parkingSlots[i].vehicleNumber;

                cout << "\nOwner Name: "
                     << parkingSlots[i].ownerName;

                cout << "\nVehicle Type: "
                     << parkingSlots[i].vehicleType;

                cout << "\n";
            }
            else
            {
                cout << "Empty\n";
            }
        }
    }

    // ================= SHOW WAITING QUEUE =================

    void showWaitingQueue()
    {
        if (waitingQueue.empty())
        {
            cout << "\nNo Vehicles in Waiting Queue.\n";
            return;
        }

        queue<Vehicle> temp = waitingQueue;

        cout << "\n===== WAITING QUEUE =====\n";

        while (!temp.empty())
        {
            Vehicle v = temp.front();

            cout << "\nVehicle Number: "
                 << v.vehicleNumber;

            cout << "\nOwner Name: "
                 << v.ownerName;

            cout << "\nVehicle Type: "
                 << v.vehicleType;

            cout << "\n";

            temp.pop();
        }
    }

    // ================= SHOW REMOVED HISTORY =================

    void showRemovedHistory()
    {
        if (removedHistory.empty())
        {
            cout << "\nNo Removed Vehicle History.\n";
            return;
        }

        stack<Vehicle> temp = removedHistory;

        cout << "\n===== REMOVED VEHICLE HISTORY =====\n";

        while (!temp.empty())
        {
            Vehicle v = temp.top();

            cout << "\nVehicle Number: "
                 << v.vehicleNumber;

            cout << "\nOwner Name: "
                 << v.ownerName;

            cout << "\nVehicle Type: "
                 << v.vehicleType;

            cout << "\n";

            temp.pop();
        }
    }

    // ================= SAVE DATA =================

    void saveData()
    {
        ofstream file("parkingData.txt");

        Node* temp = head;

        while (temp != NULL)
        {
            file << temp->data.vehicleNumber
                 << " "
                 << temp->data.ownerName
                 << " "
                 << temp->data.vehicleType
                 << " "
                 << temp->data.slotNumber
                 << " "
                 << temp->data.entryTime
                 << endl;

            temp = temp->next;
        }

        file.close();

        cout << "\nData Saved Successfully!\n";
    }
};

// ================= MAIN FUNCTION =================

int main()
{
    ParkingSystem ps;

    int choice;

    do
    {
        cout << "\n\n====== SMART PARKING MANAGEMENT SYSTEM ======\n";

        cout << "\n1. Park Vehicle";
        cout << "\n2. Remove Vehicle";
        cout << "\n3. Search Vehicle";
        cout << "\n4. Display Parking Status";
        cout << "\n5. Show Waiting Queue";
        cout << "\n6. Show Removed Vehicle History";
        cout << "\n7. Display Vehicle Records";
        cout << "\n8. Save Data";
        cout << "\n9. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            ps.parkVehicle();
            break;

        case 2:
            ps.removeVehicle();
            break;

        case 3:
            ps.searchVehicle();
            break;

        case 4:
            ps.displayParkingStatus();
            break;

        case 5:
            ps.showWaitingQueue();
            break;

        case 6:
            ps.showRemovedHistory();
            break;

        case 7:
            ps.displayVehicleRecords();
            break;

        case 8:
            ps.saveData();
            break;

        case 9:
            cout << "\nThank you for using my Smart Parking System...\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 9);

    return 0;
}