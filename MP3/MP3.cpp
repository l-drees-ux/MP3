//Landen Drees MP3 Fuel Logs



#include <iostream>
#include <cstdio>
#include <cctype>
#include <limits>
using namespace std;

const int MAX_FILLUPS = 20;

// Function prototypes
double toGallons(double amount, char unit);
double fillUpCost(double amount, double pricePerUnit);
double milesPerGallon(double miles, double gallons);
double costPerMile(double cost, double miles);
double sumOf(double values[], int count);
int indexOfSmallest(double values[], int count);
int indexOfLargest(double values[], int count);
double getValidNumber();

int main()
{
    int fillups;
    double odometer[MAX_FILLUPS + 1];
    double amount[MAX_FILLUPS];
    char unit[MAX_FILLUPS];
    double price[MAX_FILLUPS];
    double totalSale[MAX_FILLUPS];
    char currency[MAX_FILLUPS];

    double miles[MAX_FILLUPS];
    double gallons[MAX_FILLUPS];
    double mpg[MAX_FILLUPS];
    double cost[MAX_FILLUPS];
    double costMile[MAX_FILLUPS];

    double budget;
    double exchangeRate;
    char budgetCurrency;

    cout << "Enter starting odometer reading: ";
    odometer[0] = getValidNumber();

    cout << "Enter number of fill-ups: ";
    double countInput = getValidNumber();

    while (countInput < 1 || countInput > MAX_FILLUPS ||
        countInput != (int)countInput)
    {
        cout << "Invalid number. Enter a whole number from 1 to 20: ";
        countInput = getValidNumber();
    }

    fillups = (int)countInput;

    cout << "Enter budget currency (U for USD, C for CAD): ";
    cin >> budgetCurrency;
    budgetCurrency = toupper(budgetCurrency);

    while (budgetCurrency != 'U' && budgetCurrency != 'C')
    {
        cout << "Invalid currency. Enter U or C: ";
        cin >> budgetCurrency;
        budgetCurrency = toupper(budgetCurrency);
    }

    cout << "Enter CAD to USD exchange rate (USD for 1 CAD): ";
    exchangeRate = getValidNumber();

    while (exchangeRate <= 0)
    {
        cout << "Enter a positive exchange rate: ";
        exchangeRate = getValidNumber();
    }

    for (int i = 0; i < fillups; i++)
    {
        bool valid = false;

        while (!valid)
        {
            cout << "Fill-up " << i + 1 << endl;

            cout << "Enter odometer reading: ";
            odometer[i + 1] = getValidNumber();

            cout << "Enter fuel amount: ";
            amount[i] = getValidNumber();

            cout << "Enter unit (G or L): ";
            cin >> unit[i];
            unit[i] = toupper(unit[i]);

            cout << "Enter price per unit: ";
            price[i] = getValidNumber();

            cout << "Enter total sale: ";
            totalSale[i] = getValidNumber();

            if ((unit[i] != 'G' && unit[i] != 'L') ||
                odometer[i + 1] <= odometer[i] ||
                amount[i] <= 0 ||
                price[i] < 0 ||
                totalSale[i] < 0)
            {
                cout << "Invalid fill-up information. Try again.\n";
            }
            else
            {
                valid = true;
            }
        }

        cout << "Currency for fill-up " << i + 1
            << " (U for USD, C for CAD): ";
        cin >> currency[i];
        currency[i] = toupper(currency[i]);

        while (currency[i] != 'U' && currency[i] != 'C')
        {
            cout << "Invalid currency. Enter U or C: ";
            cin >> currency[i];
            currency[i] = toupper(currency[i]);
        }

        cout << endl;
    }

    cout << "Enter fuel budget for the trip: ";
    budget = getValidNumber();

    while (budget < 0)
    {
        cout << "Enter a nonnegative budget: ";
        budget = getValidNumber();
    }

    // Calculate each leg
    for (int i = 0; i < fillups; i++)
    {
        miles[i] = odometer[i + 1] - odometer[i];
        gallons[i] = toGallons(amount[i], unit[i]);
        mpg[i] = milesPerGallon(miles[i], gallons[i]);

        // Calculate cost using amount and price
        double calculatedCost = fillUpCost(amount[i], price[i]);

        // Check for differences with the pump total
        if (calculatedCost - totalSale[i] > 0.05 ||
            totalSale[i] - calculatedCost > 0.05)
        {
            printf("Note: Fill-up %d has a cost difference.\n", i + 1);
        }

        // Use the total sale shown on the pump
        cost[i] = totalSale[i];

        // Convert to the budget currency
        if (currency[i] == 'C' && budgetCurrency == 'U')
        {
            cost[i] = cost[i] * exchangeRate;
        }
        else if (currency[i] == 'U' && budgetCurrency == 'C')
        {
            cost[i] = cost[i] / exchangeRate;
        }

        costMile[i] = costPerMile(cost[i], miles[i]);
    }

    const char* currencyName;

    if (budgetCurrency == 'U')
    {
        currencyName = "USD";
    }
    else
    {
        currencyName = "CAD";
    }

    // Print report
    printf("\nFuel Log Report (%s)\n", currencyName);
    printf("Leg      Miles   Gallons     MPG        Cost   Cost/mile\n");

    for (int i = 0; i < fillups; i++)
    {
        printf("%3d %10.1f %9.2f %7.1f   $%8.2f   $%8.3f\n",
            i + 1, miles[i], gallons[i], mpg[i],
            cost[i], costMile[i]);
    }

    double totalMiles = sumOf(miles, fillups);
    double totalGallons = sumOf(gallons, fillups);
    double totalCost = sumOf(cost, fillups);

    double overallMPG = milesPerGallon(totalMiles, totalGallons);
    double overallCostMile = costPerMile(totalCost, totalMiles);

    int cheapest = indexOfSmallest(costMile, fillups);
    int expensive = indexOfLargest(costMile, fillups);

    printf("\nTotal miles: %.1f\n", totalMiles);
    printf("Total gallons: %.2f\n", totalGallons);
    printf("Overall MPG: %.1f\n", overallMPG);
    printf("Total fuel cost: $%.2f %s\n", totalCost, currencyName);
    printf("Overall cost per mile: $%.3f %s\n",
        overallCostMile, currencyName);

    printf("Cheapest leg per mile: Leg %d\n", cheapest + 1);
    printf("Most expensive leg per mile: Leg %d\n", expensive + 1);

    if (totalCost < budget)
    {
        printf("Under budget by $%.2f %s\n",
            budget - totalCost, currencyName);
    }
    else if (totalCost > budget)
    {
        printf("Over budget by $%.2f %s\n",
            totalCost - budget, currencyName);
    }
    else
    {
        printf("Exactly on budget by $0.00 %s\n", currencyName);
    }

    return 0;
}

double toGallons(double amount, char unit)
{
    if (unit == 'L')
    {
        return amount / 3.78541;
    }
    else
    {
        return amount;
    }
}

double fillUpCost(double amount, double pricePerUnit)
{
    return amount * pricePerUnit;
}

double milesPerGallon(double miles, double gallons)
{
    return miles / gallons;
}

double costPerMile(double cost, double miles)
{
    return cost / miles;
}

double sumOf(double values[], int count)
{
    double total = 0;

    for (int i = 0; i < count; i++)
    {
        total += values[i];
    }

    return total;
}

int indexOfSmallest(double values[], int count)
{
    int smallest = 0;

    for (int i = 1; i < count; i++)
    {
        if (values[i] < values[smallest])
        {
            smallest = i;
        }
    }

    return smallest;
}

int indexOfLargest(double values[], int count)
{
    int largest = 0;

    for (int i = 1; i < count; i++)
    {
        if (values[i] > values[largest])
        {
            largest = i;
        }
    }

    return largest;
}

double getValidNumber()
{
    double number;

    while (!(cin >> number))
    {
        cout << "Invalid number. Try again: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    return number;
}