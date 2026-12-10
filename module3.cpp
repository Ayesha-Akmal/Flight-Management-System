#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Node
{
    int id;
    string source;
    string destination;
    string airline;
    float dep_time;
    float duration;
    int delayMinutes;
    int total;
    int booked;
    int remaining;
    int price;
    string status;
    Node* parent;
    Node* left;
    Node* right;

    Node(int ID, string src, string dstination, string airlin,
        float deptime, float d, int p)
    {
        id = ID;
        source = src;
        destination = dstination;
        airline = airlin;
        dep_time = deptime;
        duration = d;
        delayMinutes = 0;
        booked = 0;
        total = 50;
        remaining = 50;
        price = p;
        status = "Scheduled";
        left = nullptr;
        right = nullptr;
        parent = nullptr;
    }
};

class flight
{
public:
    Node* f;
    Node* root;

    flight()
    {
        root = nullptr;
    }

    flight(int ID, string src, string dstination, string airlin,
        float deptime, float d, int p)
    {
        f = new Node(ID, src, dstination, airlin, deptime, d, p);
        root = nullptr;
    }

    void insert(int ID, string src, string dstination, string airlin,
        float deptime, float d, int p)
    {
        if (search(ID) != nullptr)
        {
            cout << "id already exists" << endl;
            return;
        }

        Node* x = root;
        Node* y = nullptr;
        Node* z = new Node(ID, src, dstination, airlin, deptime, d, p);

        while (x != nullptr)
        {
            y = x;
            if (z->id < x->id)
                x = x->left;
            else
                x = x->right;
        }

        z->parent = y;
        if (y == nullptr)
            root = z;
        else if (z->id < y->id)
            y->left = z;
        else
            y->right = z;

        cout << "flight has been added" << endl;
    }

    Node* search(int ID)
    {
        Node* x = root;
        while (x != nullptr && x->id != ID)
        {
            if (ID < x->id)
                x = x->left;
            else
                x = x->right;
        }
        return x;
    }

    int conversion(float time)
    {
        int hours = time;
        float min = time - hours;
        min = min * 100;
        hours = hours * 60;
        int minutes = hours + min;
        return minutes;
    }

    void showETA(Node* x)
    {
        int depmin = conversion(x->dep_time);
        int durmin = conversion(x->duration);
        int sum = depmin + x->delayMinutes + durmin;
        int h = sum / 60;
        int m = sum % 60;
        cout << "The expected time of arrival is: " << h << ":" << m << endl;
    }

    void inorder(Node* x)
    {
        if (x != nullptr)
        {
            inorder(x->left);
            cout << "\nAirline: " << x->airline << endl;
            cout << "Flight ID: " << x->id << "\n" << x->source << "-->" << x->destination
                << "\nTotal seats: " << x->total << "\nSeats Already Booked: " << x->booked << endl;
            cout << "Remaining seats: " << x->remaining << "\nPrice: " << x->price
                << "\nDeparture Time: " << x->dep_time << "\nDuration: " << x->duration << endl;
            showETA(x);
            cout << "Status: " << x->status << endl;
            inorder(x->right);
        }
    }

    Node* minimum(Node* x)
    {
        while (x->left != nullptr)
            x = x->left;
        return x;
    }

    void transplant(Node* u, Node* v)
    {
        if (u->parent == nullptr)
            root = v;
        else if (u == u->parent->left)
            u->parent->left = v;
        else
            u->parent->right = v;

        if (v != nullptr)
            v->parent = u->parent;
    }

    void deleteNode(int ID)
    {
        Node* z = search(ID);
        if (z == nullptr)
        {
            cout << "id not found" << endl;
            return;
        }

        if (z->left == nullptr)
            transplant(z, z->right);
        else if (z->right == nullptr)
            transplant(z, z->left);
        else
        {
            Node* y = minimum(z->right);
            if (y->parent != z)
            {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
        }

        delete z;
        cout << "Flight has been deleted" << endl;
    }

    void display()
    {
        cout << "Ascending order: ";
        inorder(root);
        cout << "\n";
    }

    void booking(int ID, int book)
    {
        Node* z = search(ID);
        if (z == nullptr)
        {
            cout << "flight not found" << endl;
            return;
        }

        cout << "Airline: " << z->airline << endl;
        cout << "Flight ID: " << z->id << "\n" << z->source << "-->" << z->destination
            << "\nTotal seats: " << z->total << "\nSeats Already Booked: " << z->booked << endl;
        cout << "Remaining seats: " << z->remaining << "\nPrice: " << z->price << endl;
        cout << "Wanted to book seats: " << book << endl;

        if (z->remaining != 0 && book <= z->remaining)
        {
            z->booked = z->booked + book;
            z->remaining = z->remaining - book;
            cout << "Seats have been booked" << endl;
        }
        else if (z->remaining != 0 && book > z->remaining)
            cout << "Seats are not available enough" << endl;
        else
            cout << "All seats have already been booked" << endl;
    }

    void flightDuration(int ID)
    {
        Node* z = search(ID);
        if (z == nullptr)
        {
            cout << "Flight not found" << endl;
            return;
        }
        showETA(z);
        cout << "Status: " << z->status << endl;
    }

    void delayFlight(int ID)
    {
        Node* z = search(ID);
        if (z == nullptr)
        {
            cout << "Flight not found" << endl;
            return;
        }

        int delay;
        cout << "Enter delay in minutes: ";
        cin >> delay;
        if (delay <= 0 || z->delayMinutes + delay > 99)
        {
            cout << "Delay must keep the total delay between 1 and 99 minutes" << endl;
            return;
        }

        z->delayMinutes = z->delayMinutes + delay;
        if (z->status != "Emergency")
            z->status = "Delayed";
        cout << "Flight delay updated" << endl;
        flightDuration(ID);
    }

    void cancelFlight(int ID)
    {
        Node* z = search(ID);
        if (z == nullptr)
        {
            cout << "Flight not found" << endl;
            return;
        }

        z->status = "Cancelled";
        cout << "Flight status changed to Cancelled" << endl;
        deleteNode(ID);
    }

    void saveFlights(Node* x, ofstream& fout)
    {
        if (x != nullptr)
        {
            saveFlights(x->left, fout);
            fout << x->id << ","
                << x->source << ","
                << x->destination << ","
                << x->airline << ","
                << x->dep_time << ","
                << x->duration << ","
                << x->price << ","
                << x->status << ","
                << x->total << ","
                << x->booked << ","
                << x->remaining << ","
                << x->delayMinutes << endl;
            saveFlights(x->right, fout);
        }
    }

    void saveFlights()
    {
        ofstream fout("flights.txt");
        if (!fout)
        {
            cout << "File could not be opened!" << endl;
            return;
        }
        saveFlights(root, fout);
        fout.close();
        cout << "Flights saved successfully!" << endl;
    }

    void loadFlights()
    {
        ifstream fin("flights.txt");
        if (!fin)
        {
            cout << "File could not be opened!" << endl;
            return;
        }

        string idText, src, dest, airlin;
        string depText, durationText, priceText, flightStatus;
        string totalText, bookedText, remainingText, delayText;

        while (getline(fin, idText, ',') &&
            getline(fin, src, ',') &&
            getline(fin, dest, ',') &&
            getline(fin, airlin, ',') &&
            getline(fin, depText, ',') &&
            getline(fin, durationText, ',') &&
            getline(fin, priceText, ',') &&
            getline(fin, flightStatus, ',') &&
            getline(fin, totalText, ',') &&
            getline(fin, bookedText, ',') &&
            getline(fin, remainingText, ',') &&
            getline(fin, delayText))
        {
            int ID = stoi(idText);
            insert(ID, src, dest, airlin, stof(depText), stof(durationText), stoi(priceText));
            Node* x = search(ID);
            if (x != nullptr)
            {
                x->status = flightStatus;
                x->total = stoi(totalText);
                x->booked = stoi(bookedText);
                x->remaining = stoi(remainingText);
                x->delayMinutes = stoi(delayText);
            }
        }
        fin.close();
        cout << "Flights loaded successfully!" << endl;
    }
};



struct HeapFlight
{
    int id;
    string source;
    string destination;
    string airline;
    float dep_time;
    float duration;
    int total;
    int booked;
    int remaining;
    int price;
    string status;
    int delay;
    int priorityScore;
};

const int maximum = 100;

class MaxHeap
{
    HeapFlight f[maximum];
    int count;

public:
    MaxHeap()
    {
        count = 0;
    }

    void calculatePriority(HeapFlight& n)
    {
        if (n.status == "Scheduled")
            n.priorityScore = 100 + n.delay;
        else if (n.status == "Delayed")
            n.priorityScore = 200 + n.delay;
        else if (n.status == "Emergency")
            n.priorityScore = 300 + n.delay;
    }

    int search(int ID)
    {
        for (int i = 0; i < count; i++)
        {
            if (f[i].id == ID)
                return i;
        }
        return -1;
    }

    int conversion(float time)
    {
        int hours = time;
        float min = time - hours;
        min = min * 100;
        hours = hours * 60;
        int minutes = hours + min;
        return minutes;
    }

    bool higherPriority(HeapFlight a, HeapFlight b)
    {
        if (a.priorityScore > b.priorityScore)
            return true;
        if (a.priorityScore < b.priorityScore)
            return false;

        if (conversion(a.dep_time) < conversion(b.dep_time))
            return true;
        if (conversion(a.dep_time) > conversion(b.dep_time))
            return false;

        return a.id < b.id;
    }

    void swap(int a, int b)
    {
        HeapFlight temp = f[a];
        f[a] = f[b];
        f[b] = temp;
    }

    void heapifyUp(int index)
    {
        while (index > 0)
        {
            int parent = (index - 1) / 2;
            if (higherPriority(f[index], f[parent]))
            {
                swap(index, parent);
                index = parent;
            }
            else
                break;
        }
    }

    void heapifyDown(int index)
    {
        while (index < count)
        {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int highest = index;

            if (left < count && higherPriority(f[left], f[highest]))
                highest = left;
            if (right < count && higherPriority(f[right], f[highest]))
                highest = right;
            if (highest == index)
                break;

            swap(index, highest);
            index = highest;
        }
    }

    void rebuildHeap()
    {
        for (int i = count / 2 - 1; i >= 0; i--)
            heapifyDown(i);
    }


    void registerFlight(flight& database)
    {
        int ID;
        cout << "Enter Flight ID to register in departure queue: ";
        cin >> ID;

        Node* z = database.search(ID);
        if (z == nullptr)
        {
            cout << "Flight ID does not exist in the BST database." << endl;
            return;
        }
        if (search(ID) != -1)
        {
            cout << "Flight is already in the departure queue." << endl;
            return;
        }
        if (count == maximum)
        {
            cout << "Departure queue is full." << endl;
            return;
        }
        if (z->status != "Scheduled" && z->status != "Delayed")
        {
            cout << "Only Scheduled or Delayed flights can be registered." << endl;
            return;
        }
        if (z->delayMinutes < 0 || z->delayMinutes > 99 ||
            (z->status == "Scheduled" && z->delayMinutes != 0))
        {
            cout << "Flight delay/status is not valid for the departure queue." << endl;
            return;
        }

        HeapFlight x;
        x.id = z->id;
        x.source = z->source;
        x.destination = z->destination;
        x.airline = z->airline;
        x.dep_time = z->dep_time;
        x.duration = z->duration;
        x.total = z->total;
        x.booked = z->booked;
        x.remaining = z->remaining;
        x.price = z->price;
        x.status = z->status;
        x.delay = z->delayMinutes;
        calculatePriority(x);

        f[count] = x;
        heapifyUp(count);
        count++;
        cout << "INSERTED SUCCESSFULLY" << endl;
    }

    void displayFlight(HeapFlight x)
    {
        cout << "\nAirline: " << x.airline << endl;
        cout << "Flight ID: " << x.id << "\n" << x.source << "-->" << x.destination << endl;
        cout << "Total seats: " << x.total << "\nSeats Already Booked: " << x.booked << endl;
        cout << "Remaining seats: " << x.remaining << "\nPrice: " << x.price << endl;
        cout << "Departure Time: " << x.dep_time << endl;
        cout << "Duration: " << x.duration << endl;
        cout << "Status: " << x.status << endl;
        cout << "Delay Minutes: " << x.delay << endl;
        cout << "Priority Score: " << x.priorityScore << endl;
    }

    void viewNext()
    {
        if (count == 0)
        {
            cout << "Departure queue is empty." << endl;
            return;
        }
        cout << "Next flight to depart:" << endl;
        displayFlight(f[0]);
    }


    void syncFromDatabase(Node* z)
    {
        if (z == nullptr)
            return;

        int index = search(z->id);
        if (index == -1)
            return;

        f[index].source = z->source;
        f[index].destination = z->destination;
        f[index].airline = z->airline;
        f[index].dep_time = z->dep_time;
        f[index].duration = z->duration;
        f[index].total = z->total;
        f[index].booked = z->booked;
        f[index].remaining = z->remaining;
        f[index].price = z->price;
        f[index].status = z->status;
        f[index].delay = z->delayMinutes;
        calculatePriority(f[index]);
        rebuildHeap();
    }

    void declareEmergency(int ID, flight& database)
    {
        int index = search(ID);
        Node* z = database.search(ID);
        if (index == -1 || z == nullptr)
        {
            cout << "Flight not found in departure queue and BST database." << endl;
            return;
        }

        f[index].status = "Emergency";
        z->status = "Emergency";
        calculatePriority(f[index]);
        rebuildHeap();
        cout << "Status has been changed to Emergency." << endl;
    }

    void updateDelay(int ID, int delay, flight& database)
    {
        int index = search(ID);
        Node* z = database.search(ID);
        if (index == -1 || z == nullptr)
        {
            cout << "Flight not found in departure queue and BST database." << endl;
            return;
        }
        if (delay < 0 || delay > 99)
        {
            cout << "Delay must be from 0 to 99 minutes." << endl;
            return;
        }

        f[index].delay = delay;
        z->delayMinutes = delay;
        if (f[index].status != "Emergency")
        {
            if (delay == 0)
                f[index].status = "Scheduled";
            else
                f[index].status = "Delayed";
            z->status = f[index].status;
        }
        calculatePriority(f[index]);
        rebuildHeap();
        cout << "Delay and priority updated successfully." << endl;
    }

    void displayBoard()
    {
        if (count == 0)
        {
            cout << "No flight" << endl;
            return;
        }

        HeapFlight temp[maximum];
        int tempCount = count;
        for (int i = 0; i < count; i++)
            temp[i] = f[i];

        while (tempCount > 0)
        {
            displayFlight(temp[0]);
            temp[0] = temp[tempCount - 1];
            tempCount--;

            int index = 0;
            while (index < tempCount)
            {
                int left = 2 * index + 1;
                int right = 2 * index + 2;
                int highest = index;

                if (left < tempCount && higherPriority(temp[left], temp[highest]))
                    highest = left;
                if (right < tempCount && higherPriority(temp[right], temp[highest]))
                    highest = right;
                if (highest == index)
                    break;

                HeapFlight hold = temp[index];
                temp[index] = temp[highest];
                temp[highest] = hold;
                index = highest;
            }
        }
    }


    void clearFlight(int ID)
    {
        int index = search(ID);
        if (index == -1)
        {
            cout << "Flight not found in departure queue." << endl;
            return;
        }

        count--;
        if (index != count)
            f[index] = f[count];

        if (index < count)
        {
            if (index > 0 && higherPriority(f[index], f[(index - 1) / 2]))
                heapifyUp(index);
            else
                heapifyDown(index);
        }
        cout << "Flight cleared from departure queue. BST record is unchanged." << endl;
    }

    void saveQueue()
    {
        ofstream fout("priority_flights.txt");
        if (!fout)
        {
            cout << "File could not be opened!" << endl;
            return;
        }

        for (int i = 0; i < count; i++)
        {
            HeapFlight x = f[i];
            fout << x.id << "," << x.source << "," << x.destination << ","
                << x.airline << "," << x.dep_time << "," << x.duration << ","
                << x.price << "," << x.status << "," << x.delay << ","
                << x.total << "," << x.booked << "," << x.remaining << endl;
        }
        fout.close();
        cout << "Departure queue saved successfully!" << endl;
    }

    void loadQueue(flight& database)
    {
        ifstream fin("priority_flights.txt");
        if (!fin)
        {
            cout << "File could not be opened!" << endl;
            return;
        }

        count = 0;
        string idText, src, dst, airline, depText;
        string durationText, priceText, statusText, delayText;
        string totalText, bookedText, remainingText;

        while (getline(fin, idText, ',') && getline(fin, src, ',') &&
            getline(fin, dst, ',') && getline(fin, airline, ',') &&
            getline(fin, depText, ',') && getline(fin, durationText, ',') &&
            getline(fin, priceText, ',') && getline(fin, statusText, ',') &&
            getline(fin, delayText, ',') && getline(fin, totalText, ',') &&
            getline(fin, bookedText, ',') && getline(fin, remainingText))
        {
            if (count == maximum)
                break;

            try
            {
                int ID = stoi(idText);
                int delay = stoi(delayText);
                Node* db = database.search(ID);
                if (db == nullptr || search(ID) != -1 || delay < 0 || delay > 99)
                    continue;
                if (statusText != "Scheduled" && statusText != "Delayed" && statusText != "Emergency")
                    continue;
                if (statusText == "Scheduled" && delay != 0)
                    continue;

                HeapFlight x;
                x.id = ID;
                x.source = src;
                x.destination = dst;
                x.airline = airline;
                x.dep_time = stof(depText);
                x.duration = stof(durationText);
                x.price = stoi(priceText);
                x.status = statusText;
                x.delay = delay;
                x.total = stoi(totalText);
                x.booked = stoi(bookedText);
                x.remaining = stoi(remainingText);
                calculatePriority(x);


                db->source = x.source;
                db->destination = x.destination;
                db->airline = x.airline;
                db->dep_time = x.dep_time;
                db->duration = x.duration;
                db->price = x.price;
                db->status = x.status;
                db->delayMinutes = x.delay;
                db->total = x.total;
                db->booked = x.booked;
                db->remaining = x.remaining;

                f[count] = x;
                count++;
            }
            catch (...)
            {
                cout << "Invalid record skipped while loading." << endl;
            }
        }
        fin.close();
        rebuildHeap();
        cout << "Departure queue loaded and rebuilt successfully." << endl;
    }


    int getCount()
    {
        return count;
    }

    HeapFlight getFlight(int index)
    {
        return f[index];
    }
};

//graphs-----------------------------------------------------------------------
struct GraphEdge
{
    int flightID;
    int destination;
    GraphEdge* next;
};

class AirportGraph
{
    string airports[maximum];
    GraphEdge* adj[maximum];
    int airportCount;

    void printRoute(int routeLoc[], int routeFlight[], int legs, flight& database)
    {
        int fare = 0;
        cout << "Airports: ";
        for (int i = 0; i <= legs; i++)
        {
            cout << airports[routeLoc[i]];
            if (i < legs)
                cout << " -> ";
        }
        cout << endl << "Flight IDs: ";
        for (int i = 0; i < legs; i++)
        {
            cout << routeFlight[i] << " ";
            Node* x = database.search(routeFlight[i]);
            if (x != nullptr)
                fare += x->price;
        }
        cout << endl << "Legs: " << legs << endl;
        cout << "Total fare: " << fare << endl;
    }

    void DFS(int curr, int dest, flight& database,
        bool visited[], int routeLoc[], int routeFlight[], int legs,
        int& routes, int& minFare, int bestLoc[],
        int bestFlight[], int& minLegs)
    {
        if (curr == dest)
        {
            int fare = 0;
            for (int i = 0; i < legs; i++)
            {
                Node* x = database.search(routeFlight[i]);
                if (x != nullptr)
                    fare += x->price;
            }

            routes++;
            cout << "\nRoute " << routes << ":" << endl;
            printRoute(routeLoc, routeFlight, legs, database);

            if (fare < minFare)
            {
                minFare = fare;
                minLegs = legs;
                for (int i = 0; i <= legs; i++)
                    bestLoc[i] = routeLoc[i];
                for (int i = 0; i < legs; i++)
                    bestFlight[i] = routeFlight[i];
            }
            return;
        }

        if (legs == 4)
            return;

        GraphEdge* edge = adj[curr];
        while (edge != nullptr)
        {
            int next = edge->destination;
            if (!visited[next])
            {
                visited[next] = true;
                routeLoc[legs + 1] = next;
                routeFlight[legs] = edge->flightID;

                DFS(next, dest, database, visited, routeLoc,
                    routeFlight, legs + 1, routes, minFare,
                    bestLoc, bestFlight, minLegs);

                visited[next] = false;
            }
            edge = edge->next;
        }
    }

public:
    AirportGraph()
    {
        airportCount = 0;
        for (int i = 0; i < maximum; i++)
            adj[i] = nullptr;
    }

    int findAirport(string location)
    {
        for (int i = 0; i < airportCount; i++)
        {
            if (airports[i] == location)
                return i;
        }
        return -1;
    }

    int addAirport(string location)
    {
        int loc = findAirport(location);
        if (loc != -1)
            return loc;
        if (airportCount == maximum)
            return -1;

        airports[airportCount] = location;
        airportCount++;
        return airportCount - 1;
    }

    void addFlight(Node* x)
    {
        if (x == nullptr)
            return;

        int srcLoc = addAirport(x->source);
        int destLoc = addAirport(x->destination);
        if (srcLoc == -1 || destLoc == -1)
            return;

        GraphEdge* curr = adj[srcLoc];
        GraphEdge* prev = nullptr;
        while (curr != nullptr && curr->flightID < x->id)
        {
            prev = curr;
            curr = curr->next;
        }
        if (curr != nullptr && curr->flightID == x->id)
            return;

        GraphEdge* newEdge = new GraphEdge;
        newEdge->flightID = x->id;
        newEdge->destination = destLoc;
        newEdge->next = curr;
        if (prev == nullptr)
            adj[srcLoc] = newEdge;
        else
            prev->next = newEdge;
    }

    void removeFlight(int ID)
    {
        for (int i = 0; i < airportCount; i++)
        {
            GraphEdge* curr = adj[i];
            GraphEdge* prev = nullptr;
            while (curr != nullptr)
            {
                if (curr->flightID == ID)
                {
                    if (prev == nullptr)
                        adj[i] = curr->next;
                    else
                        prev->next = curr->next;
                    delete curr;
                    return;
                }
                prev = curr;
                curr = curr->next;
            }
        }
    }

    void clearGraph()
    {
        for (int i = 0; i < airportCount; i++)
        {
            GraphEdge* curr = adj[i];
            while (curr != nullptr)
            {
                GraphEdge* temp = curr;
                curr = curr->next;
                delete temp;
            }
            adj[i] = nullptr;
        }
        airportCount = 0;
    }
    void buildGraph(MaxHeap& heap, flight& database)
    {
        clearGraph();
        for (int i = 0; i < heap.getCount(); i++)
        {
            HeapFlight qFlight = heap.getFlight(i);
            Node* rec = database.search(qFlight.id);
            if (rec == nullptr)
            {
                cout << "Flight ID " << qFlight.id
                    << " skipped: it does not exist in the BST." << endl;
            }
            else
                addFlight(rec);
        }
        cout << "Airport graph built from the departure queue." << endl;
    }

    void displayNetwork()
    {
        if (airportCount == 0)
        {
            cout << "Airport network is empty." << endl;
            return;
        }

        cout << "\n========== AIRPORT NETWORK ==========" << endl;
        for (int i = 0; i < airportCount; i++)
        {
            cout << airports[i] << ": ";
            GraphEdge* curr = adj[i];
            if (curr == nullptr)
                cout << "No outgoing flights";
            while (curr != nullptr)
            {
                cout << "Flight " << curr->flightID << " -> "
                    << airports[curr->destination];
                if (curr->next != nullptr)
                    cout << ", ";
                curr = curr->next;
            }
            cout << endl;
        }
    }

    void reachableAirports(string src)
    {
        int startLoc = findAirport(src);
        if (startLoc == -1)
        {
            cout << "Airport not found." << endl;
            return;
        }

        bool visited[maximum] = { false };
        int queue[maximum];
        int front = 0, rear = 0;
        visited[startLoc] = true;
        queue[rear++] = startLoc;

        cout << "Airports reachable from " << src << ":" << endl;
        while (front < rear)
        {
            int curr = queue[front++];
            GraphEdge* edge = adj[curr];
            while (edge != nullptr)
            {
                int next = edge->destination;
                if (!visited[next])
                {
                    visited[next] = true;
                    queue[rear++] = next;
                    cout << airports[next] << endl;
                }
                edge = edge->next;
            }
        }
    }

    void fewestLegRoute(string src, string dest, flight& database)
    {
        int startLoc = findAirport(src);
        int endLoc = findAirport(dest);
        if (startLoc == -1 || endLoc == -1)
        {
            cout << "Airport not found." << endl;
            return;
        }

        bool visited[maximum] = { false };
        int par[maximum];
        int dist[maximum];
        int parFlight[maximum];
        int queue[maximum];
        for (int i = 0; i < airportCount; i++)
        {
            par[i] = -1;
            dist[i] = -1;
            parFlight[i] = -1;
        }

        int front = 0, rear = 0;
        visited[startLoc] = true;
        dist[startLoc] = 0;
        queue[rear++] = startLoc;

        while (front < rear)
        {
            int curr = queue[front++];
            GraphEdge* edge = adj[curr];
            while (edge != nullptr)
            {
                int next = edge->destination;
                if (!visited[next])
                {
                    visited[next] = true;
                    par[next] = curr;
                    parFlight[next] = edge->flightID;
                    dist[next] = dist[curr] + 1;
                    queue[rear++] = next;
                }
                edge = edge->next;
            }
        }

        if (dist[endLoc] == -1)
        {
            cout << "No route available from " << src << " to " << dest << "." << endl;
            return;
        }

        int routeLoc[maximum];
        int routeFlight[maximum];
        int length = 0;
        int curr = endLoc;
        while (curr != startLoc)
        {
            routeLoc[length] = curr;
            routeFlight[length] = parFlight[curr];
            curr = par[curr];
            length++;
        }
        routeLoc[length] = startLoc;

        int orderedAirports[maximum];
        int orderedFlights[maximum];
        for (int i = 0; i <= length; i++)
            orderedAirports[i] = routeLoc[length - i];
        for (int i = 0; i < length; i++)
            orderedFlights[i] = routeFlight[length - 1 - i];

        cout << "Fewest-leg route:" << endl;
        printRoute(orderedAirports, orderedFlights, length, database);
    }

    void allRoutes(string src, string dest, flight& database)
    {
        int startLoc = findAirport(src);
        int endLoc = findAirport(dest);
        if (startLoc == -1 || endLoc == -1)
        {
            cout << "Airport not found." << endl;
            return;
        }

        bool visited[maximum] = { false };
        int routeLoc[5];
        int routeFlight[4];
        int bestLoc[5];
        int bestFlight[4];
        int routes = 0;
        int minFare = 2147483647;
        int minLegs = 0;

        visited[startLoc] = true;
        routeLoc[0] = startLoc;
        DFS(startLoc, endLoc, database, visited, routeLoc, routeFlight,
            0, routes, minFare, bestLoc, bestFlight, minLegs);

        if (routes == 0)
        {
            cout << "No route available from " << src << " to " << dest << "." << endl;
            return;
        }

        cout << "\n*** LOWEST-FARE ROUTE ***" << endl;
        printRoute(bestLoc, bestFlight, minLegs, database);
    }
};

int main()
{
    flight f;
    MaxHeap h;
    AirportGraph g;
    f.loadFlights();
    h.loadQueue(f);
    g.buildGraph(h, f);

    int ID, p, book, delay;
    float duration, dprturetme;
    string src, airlin, dest;
    int choice = -1;

    while (choice != 0)
    {
        cout << "\n====== FLIGHT MANAGEMENT SYSTEM =====" << endl;
        cout << "BST: ---" << endl;
        cout << "1. Add New Flight" << endl;
        cout << "2. Search Flight By ID" << endl;
        cout << "3. Delete Flight By ID" << endl;
        cout << "4. Display All Flights" << endl;
        cout << "5. Calculate Flight Duration and ETA" << endl;
        cout << "6. Book Seats" << endl;
        cout << "7. Delay Flight" << endl;
        cout << "8. Cancel Flight" << endl;
        cout << "9. Save Flights to File" << endl;
        cout << "10. Load Flights from File" << endl;
        cout << "MAX-HEAP:" << endl;
        cout << "11. Register Existing BST Flight in Departure Queue" << endl;
        cout << "12. View Next Flight" << endl;
        cout << "13. Clear Flight from Departure Queue" << endl;
        cout << "14. Declare Emergency" << endl;
        cout << "15. Report/Update Delay" << endl;
        cout << "16. Display Departure Board" << endl;
        cout << "17. Save Departure Queue" << endl;
        cout << "18. Load Departure Queue" << endl;
        cout << "AIRPORT AND ROUTE FINDER:" << endl;
        cout << "19. Display Airport network" << endl;
        cout << "20. Display Reachable Airports" << endl;
        cout << "21. Find Fewest Leg Route" << endl;
        cout << "22. Display all routes and lowest fare" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter the number: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter the id, source, destination, airline, departure time, flight duration and ticket price:" << endl;
            cin >> ID >> src >> dest >> airlin >> dprturetme >> duration >> p;
            f.insert(ID, src, dest, airlin, dprturetme, duration, p);
            break;
        case 2:
        {
            cout << "Enter the id of the flight you want to search:" << endl;
            cin >> ID;
            Node* z = f.search(ID);
            if (z == nullptr)
                cout << "flight not found" << endl;
            else
            {
                cout << "Found" << endl;
                cout << "Airline: " << z->airline << endl;
                cout << "Flight ID: " << z->id << "\n" << z->source << "-->" << z->destination
                    << "\nTotal seats: " << z->total << "\nSeats Already Booked: " << z->booked << endl;
                cout << "Remaining seats: " << z->remaining << "\nPrice: " << z->price
                    << "\nDeparture Time: " << z->dep_time << "\nDuration: " << z->duration << endl;
                f.flightDuration(ID);
            }
            break;
        }
        case 3:
            cout << "Enter the id of the flight you want to delete:" << endl;
            cin >> ID;
            h.clearFlight(ID);
            f.deleteNode(ID);
            g.removeFlight(ID);
            break;
        case 4:
            f.display();
            break;
        case 5:
            cout << "Enter the flight ID: " << endl;
            cin >> ID;
            f.flightDuration(ID);
            break;
        case 6:
            cout << "Enter the flight ID and number of seats you want to book:" << endl;
            cin >> ID >> book;
            f.booking(ID, book);
            h.syncFromDatabase(f.search(ID));
            break;
        case 7:
            cout << "Enter the flight ID you want to delay:" << endl;
            cin >> ID;
            f.delayFlight(ID);
            h.syncFromDatabase(f.search(ID));
            break;
        case 8:
            cout << "Enter the flight ID you want to cancel:" << endl;
            cin >> ID;
            h.clearFlight(ID);
            f.cancelFlight(ID);
            g.removeFlight(ID);
            break;
        case 9:
            f.saveFlights();
            break;
        case 10:
            f.loadFlights();
            g.buildGraph(h, f);
            break;
        case 11:
            h.registerFlight(f);
            g.buildGraph(h, f);
            break;
        case 12:
            h.viewNext();
            break;
        case 13:
            cout << "Enter Flight ID to clear: ";
            cin >> ID;
            h.clearFlight(ID);
            g.removeFlight(ID);
            break;
        case 14:
            cout << "Enter Flight ID to declare Emergency: ";
            cin >> ID;
            h.declareEmergency(ID, f);
            break;
        case 15:
            cout << "Enter Flight ID and delay minutes: ";
            cin >> ID >> delay;
            h.updateDelay(ID, delay, f);
            break;
        case 16:
            h.displayBoard();
            break;
        case 17:
            h.saveQueue();
            break;
        case 18:
            h.loadQueue(f);
            g.buildGraph(h, f);
            break;
        case 19:
            g.displayNetwork();
            break;
        case 20:
            cout << "Enter source airport: ";
            cin >> src;
            g.reachableAirports(src);
            break;
        case 21:
            cout << "Enter source and destination airports: ";
            cin >> src >> dest;
            g.fewestLegRoute(src, dest, f);
            break;
        case 22:
            cout << "Enter source and destination airports: ";
            cin >> src >> dest;
            g.allRoutes(src, dest, f);
            break;
        case 0:
            cout << "Thank you" << endl;
            break;
        default:
            cout << "Invalid choice" << endl;
        }
    }
    return 0;
}
