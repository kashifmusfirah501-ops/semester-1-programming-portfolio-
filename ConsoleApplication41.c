/*
    Smart Travel Planner - Component 2 (Phase 1)
    Student 1: Musfirah Kashif (F26BSCS027)
    Student 2: Khadija Nadeem (F26BSCS055)
*/

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int MAX_TRAVELLERS = 10;
const int MAX_DAYS = 30;

// Function prototypes
void showMenu();
void planTrip();
int getDestination();
int getTravellers();
int getDays();
void getActivities(bool& sightseeing, bool& hiking, bool& boating,
    bool& museum, bool& adventure);
int getBudget();
int calculateCost(int destination, int travellers, int days,
    bool sightseeing, bool hiking, bool boating,
    bool museum, bool adventure, int& accommodation,
    int& transport, int& food, int& activities);
bool checkBudget(int total, int budget);
void showResult(int accommodation, int transport, int food,
    int activities, int total, int budget, bool withinBudget);
void showDestinations();
void showActivities();
void showError(string message);
void showGoodbye();
bool isInRange(int value, int low, int high);
string getDestinationName(int destination);
int getAccommodationRate(int destination);
int getTransportRate(int destination);
int getFoodRate(int destination);
string getActivityName(int activity);
int getActivityPrice(int activity);
int calcAccommodation(int destination, int travellers, int days);
int calcTransport(int destination, int travellers);
int calcFood(int destination, int travellers, int days);
int calcActivities(int travellers, bool sightseeing, bool hiking,
    bool boating, bool museum, bool adventure);
void showTripDetails(int destination, int travellers, int days,
    bool sightseeing, bool hiking, bool boating,
    bool museum, bool adventure);

// Main function: shows the menu until the user exits.
int main()
{
    int choice;

    do
    {
        showMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
            planTrip();
        else if (choice == 2)
            showDestinations();
        else if (choice == 3)
            showGoodbye();
        else
            showError("Invalid choice. Please enter 1, 2 or 3.");

    } while (choice != 3);

    return 0;
}

// Displays the main menu.
void showMenu()
{
    cout << "\n===== SMART TRAVEL PLANNER =====\n";
    cout << "1. Plan a trip\n";
    cout << "2. View available destinations\n";
    cout << "3. Exit\n";
}

// Runs all steps needed to plan one trip.
void planTrip()
{
    int destination = getDestination();
    int travellers = getTravellers();
    int days = getDays();

    bool sightseeing, hiking, boating, museum, adventure;
    getActivities(sightseeing, hiking, boating, museum, adventure);

    int budget = getBudget();
    int accommodation, transport, food, activities;

    int total = calculateCost(destination, travellers, days,
        sightseeing, hiking, boating, museum,
        adventure, accommodation, transport,
        food, activities);

    showTripDetails(destination, travellers, days, sightseeing,
        hiking, boating, museum, adventure);

    bool withinBudget = checkBudget(total, budget);
    showResult(accommodation, transport, food, activities,
        total, budget, withinBudget);
}

// Gets a valid destination number.
int getDestination()
{
    int destination;
    showDestinations();

    do
    {
        cout << "Enter destination number (1-4): ";
        cin >> destination;
        if (!isInRange(destination, 1, 4))
            showError("Destination must be from 1 to 4.");
    } while (!isInRange(destination, 1, 4));

    return destination;
}

// Gets a valid number of travellers.
int getTravellers()
{
    int travellers;
    do
    {
        cout << "Enter number of travellers (1-10): ";
        cin >> travellers;
        if (!isInRange(travellers, 1, MAX_TRAVELLERS))
            showError("Travellers must be from 1 to 10.");
    } while (!isInRange(travellers, 1, MAX_TRAVELLERS));

    return travellers;
}

// Gets a valid trip duration.
int getDays()
{
    int days;
    do
    {
        cout << "Enter trip duration in days (1-30): ";
        cin >> days;
        if (!isInRange(days, 1, MAX_DAYS))
            showError("Days must be from 1 to 30.");
    } while (!isInRange(days, 1, MAX_DAYS));

    return days;
}

// Takes activity choices and prevents selecting an activity twice.
void getActivities(bool& sightseeing, bool& hiking, bool& boating,
    bool& museum, bool& adventure)
{
    int choice;
    sightseeing = hiking = boating = museum = adventure = false;

    do
    {
        showActivities();
        cout << "Enter activity number (0 to finish): ";
        cin >> choice;

        if (choice == 0)
            break;

        if (!isInRange(choice, 1, 5))
        {
            showError("Activity choice must be from 0 to 5.");
        }
        else if (choice == 1)
        {
            if (sightseeing)
                cout << "Sightseeing is already added. Choose another one.\n";
            else
                sightseeing = true;
        }
        else if (choice == 2)
        {
            if (hiking)
                cout << "Hiking is already added. Choose another one.\n";
            else
                hiking = true;
        }
        else if (choice == 3)
        {
            if (boating)
                cout << "Boating is already added. Choose another one.\n";
            else
                boating = true;
        }
        else if (choice == 4)
        {
            if (museum)
                cout << "Museum is already added. Choose another one.\n";
            else
                museum = true;
        }
        else if (choice == 5)
        {
            if (adventure)
                cout << "Adventure is already added. Choose another one.\n";
            else
                adventure = true;
        }
    } while (choice != 0);
}

// Gets a positive budget.
int getBudget()
{
    int budget;
    do
    {
        cout << "Enter your budget (PKR): ";
        cin >> budget;
        if (budget <= 0)
            showError("Budget must be greater than 0.");
    } while (budget <= 0);

    return budget;
}

// Calculates all four costs and returns the total.
int calculateCost(int destination, int travellers, int days,
    bool sightseeing, bool hiking, bool boating,
    bool museum, bool adventure, int& accommodation,
    int& transport, int& food, int& activities)
{
    accommodation = calcAccommodation(destination, travellers, days);
    transport = calcTransport(destination, travellers);
    food = calcFood(destination, travellers, days);
    activities = calcActivities(travellers, sightseeing, hiking,
        boating, museum, adventure);

    return accommodation + transport + food + activities;
}



// Checks whether the total is within the budget.

// Displays the cost breakdown and budget status.
void showResult(int accommodation, int transport, int food,
    int activities, int total, int budget, bool withinBudget)
{
    cout << "\n----- COST SUMMARY -----\n";
    cout << "Accommodation: PKR " << accommodation << "\n";
    cout << "Transport: PKR " << transport << "\n";
    cout << "Food: PKR " << food << "\n";
    cout << "Activities: PKR " << activities << "\n";
    cout << "Total estimated cost: PKR " << total << "\n";
    cout << "Budget: PKR " << budget << "\n";

    if (withinBudget)
        cout << "WITHIN BUDGET - remaining PKR " << budget - total << "\n";
    else
        cout << "OVER BUDGET - exceeded by PKR " << total - budget << "\n";
}

// Displays all destinations and their rates.
void showDestinations()
{
    cout << "\n----- AVAILABLE DESTINATIONS -----\n";
    cout << "1. Murree - Accommodation: 9000, Transport: 4000, Food: 3000\n";
    cout << "2. Hunza  - Accommodation: 12000, Transport: 15000, Food: 3000\n";
    cout << "3. Swat   - Accommodation: 8000, Transport: 6000, Food: 2000\n";
    cout << "4. Naran  - Accommodation: 10000, Transport: 8000, Food: 2500\n";
}

// Displays activities and their prices.
void showActivities()
{
    cout << "\n----- ACTIVITIES -----\n";
    cout << "1. Sightseeing - PKR 600\n";
    cout << "2. Hiking - PKR 1200\n";
    cout << "3. Boating - PKR 1100\n";
    cout << "4. Museum - PKR 350\n";
    cout << "5. Adventure - PKR 1800\n";
    cout << "0. Finish selection\n";
}

// Displays an error message.
void showError(string message)
{
    cout << "Error: " << message << "\n";
}

// Displays the exit message.
void showGoodbye()
{
    cout << "Thank you for using Smart Travel Planner. Goodbye!\n";
}

// Checks whether a value is within a given range.
bool isInRange(int value, int low, int high)
{
    return value >= low && value <= high;
}

// Returns the name of a destination.
string getDestinationName(int destination)
{
    if (destination == 1) return "Murree";
    if (destination == 2) return "Hunza";
    if (destination == 3) return "Swat";
    return "Naran";
}

// Returns the accommodation rate for a destination.
int getAccommodationRate(int destination)
{
    if (destination == 1) return 9000;
    if (destination == 2) return 12000;
    if (destination == 3) return 8000;
    return 10000;
}

// Returns the transport rate for a destination.
int getTransportRate(int destination)
{
    if (destination == 1) return 4000;
    if (destination == 2) return 15000;
    if (destination == 3) return 6000;
    return 8000;
}

// Returns the food rate for a destination.
int getFoodRate(int destination)
{
    if (destination == 1) return 3000;
    if (destination == 2) return 3000;
    if (destination == 3) return 2000;
    return 2500;
}

// Returns the name of an activity.
string getActivityName(int activity)
{
    if (activity == 1) return "Sightseeing";
    if (activity == 2) return "Hiking";
    if (activity == 3) return "Boating";
    if (activity == 4) return "Museum";
    return "Adventure";
}

// Returns the price of an activity.
int getActivityPrice(int activity)
{
    if (activity == 1) return 600;
    if (activity == 2) return 1200;
    if (activity == 3) return 1100;
    if (activity == 4) return 350;
    return 1800;
}

// Calculates accommodation cost.
int calcAccommodation(int destination, int travellers, int days)
{
    int rooms = (travellers + 1) / 2;
    int nights = days - 1;
    return rooms * nights * getAccommodationRate(destination);
}

// Calculates transport cost.
int calcTransport(int destination, int travellers)
{
    return travellers * getTransportRate(destination);
}

// Calculates food cost.
int calcFood(int destination, int travellers, int days)
{
    return travellers * days * getFoodRate(destination);
}

// Calculates the cost of selected activities.
int calcActivities(int travellers, bool sightseeing, bool hiking,
    bool boating, bool museum, bool adventure)
{
    int price = 0;
    if (sightseeing) price += getActivityPrice(1);
    if (hiking) price += getActivityPrice(2);
    if (boating) price += getActivityPrice(3);
    if (museum) price += getActivityPrice(4);
    if (adventure) price += getActivityPrice(5);
    return travellers * price;
}

// Displays trip information and selected activities.
void showTripDetails(int destination, int travellers, int days,
    bool sightseeing, bool hiking, bool boating,
    bool museum, bool adventure)
{
    cout << "\n----- TRIP DETAILS -----\n";
    cout << "Destination: " << getDestinationName(destination) << "\n";
    cout << "Travellers: " << travellers << "\n";
    cout << "Duration: " << days << " days\n";
    cout << "Selected activities: ";

    bool any = false;
    if (sightseeing) { cout << "Sightseeing "; any = true; }
    if (hiking) { cout << "Hiking "; any = true; }
    if (boating) { cout << "Boating "; any = true; }
    if (museum) { cout << "Museum "; any = true; }
    if (adventure) { cout << "Adventure "; any = true; }
    if (!any) cout << "None";
    cout << "\n";
}