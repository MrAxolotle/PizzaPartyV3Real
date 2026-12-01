//Not made by ai

#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

const double NUM_SLICES = 8.0; // number of slices per pizza
const double GST_Tax = 0.05; // 5% in decimal
const int SHOPS = 3; // number of shops

//PROTOTYPES
void printBanner();
int calcSlicesNeeded(int guests, int slicesPerGuest);
int calcPizzasNeeded(int sliceNeed);
int findCheapest(double quotes[]);
double calcSubtotal(int pizzaNeed, double cheapest);
double calcGst(double subtotal);
double calcCostPerGuest(double total, int guests);
double calcAverageQuote(double quotes[]);
void printQuotes(string shopNames[], double quotes[]);
void applyCoupon(double &subtotal, double couponPercent);
bool isWithinBudget(double total, double budget);

//MAIN INT
int main()
{
    string name = " ";
    string shops = " ";
    double couponPercent = 0.0;
    double budget = 0.0;
    int guests = 0;
    int slicesPerGuest = 0;
    int sliceNeed = 0;
    int pizzaNeed = 0;
    double subtotal = 0.0;
    double gst = 0.0;
    double total = 0.0;
    double perGuest = 0.0;
    int cheapest = 0;
    double averageQuote = 0.0;

    string shopNames[3] = {"Slice Haven", "Crust Corner", "Oven Fresh" };
    double quotes[3];

    cout << fixed << setprecision(2);

    cout << "What will the party be called? " << endl;
    getline(cin, name);

    cout << "How many guests will there be? " << endl;
    cin >> guests;

    cout << "How many slices per guest? " << endl;
    cin >> slicesPerGuest;

    cout << "Enter the quote for " << shopNames[0] << " $";
    cin >> quotes[0];
    cout << "Enter the quote for " << shopNames[1] << " $";
    cin >> quotes[1];
    cout << "Enter the quote for " << shopNames[2] << " $";
    cin >> quotes[2];

    cout << "Enter the coupon discount (% off, 0 if none): ";
    cin >> couponPercent;

    cout << "Enter your budget: ";
    cin >> budget;



    sliceNeed = calcSlicesNeeded(guests, slicesPerGuest);

    pizzaNeed = calcPizzasNeeded(sliceNeed);


    averageQuote = calcAverageQuote(quotes);

    printQuotes(shopNames, quotes);

    cheapest = findCheapest(quotes);

    subtotal = calcSubtotal(pizzaNeed, quotes[cheapest]);

    gst = calcGst(subtotal);

    total = subtotal + gst;

    perGuest = calcCostPerGuest(total, guests);

    cout << "Party name: " << name << endl;
    cout << "Number of guests: " << guests << endl;
    cout << "Slices per guest: " << slicesPerGuest <<  endl;
    cout << "Coupon (% off, 0 if none): " << couponPercent << "%" << endl;
    cout << "Party budget: $" << budget << endl;
    cout << endl;
    printBanner();
    cout << "Party:           " << name << endl;
    cout << "Guests:          " << guests << endl;
    cout << "Slices needed:   " << sliceNeed << endl;
    cout << "Pizzas to order: " << pizzaNeed << endl;
    cout << "-------------------------------" << endl;
    printQuotes(shopNames, quotes);
    cout << "Average quote:   $" << averageQuote << endl;
    cout << "Cheapest Shop:  " << shopNames[cheapest] << endl;
    cout << "-------------------------------" << endl;
    cout << "Subtotal:        $" << subtotal << endl;

    applyCoupon(subtotal, couponPercent);
    cout << "After Coupon:    $" << subtotal << endl;

    gst = calcGst(subtotal);

    total = subtotal + gst;

    perGuest = calcCostPerGuest(total, guests);

    cout << "GST (5%):        $" << gst << endl;
    cout << "Total:           $" << total << endl;
    cout << "Per guest:       $" << perGuest << endl;
    cout << "-------------------------------" << endl;
    cout << "Budget:          $" << budget << endl;
    cout << "Within Budget?   ";
        if (isWithinBudget(total, budget))
    {
        cout << "YES" << endl;
    }else
    {
        cout << "NO" << endl;
    }
    cout << "===============================" << endl;


    return 0;
}

//FUNCTION DEFINITIONS

//purpose: Prints a three-line banner at the top of the receipt
//inputs: None
//outputs: None
void printBanner()
{
    cout << "===============================" << endl;
    cout << "     PIZZA PARTY PLANNER" << endl;
    cout << "===============================" << endl;
}

//purpose:calculates the total slices that the guests will eat
//inputs: guests - the amount of guests
//        slicesPerGuest - the amount of slices each guest gets
//outputs: returns the slices needed
int calcSlicesNeeded(int guests, int slicesPerGuest)
{
    return guests * slicesPerGuest;
}

//purpose:Calculates the amount of pizzas needed rounded up
//inputs: slicesNeeded - the amount of slices needed
//outputs: return the amount of pizzas needed
int calcPizzasNeeded(int sliceNeed)
{
    return ceil(sliceNeed / NUM_SLICES);
}

//purpose: Gets the total cost before tax
//inputs: pizzas - amount of pizzas needed
//        pricePerPizza - the cost of a single pizza
//outputs: returns the subtotal
double calcSubtotal(int pizzaNeed, double cheapest)
{
    return pizzaNeed * cheapest;
}

//purpose: calculates the tax of the subtotal
//inputs: subtotal - the cost before tax
//outputs: returns the tax for the subtotal
double calcGst(double subtotal)
{
    return subtotal * GST_Tax;
}

//purpose: Calculates the amount each guest has to pay
//inputs: total - the total cost including tax
//        guests - the number of people present
//outputs: returns each guests share of the total
double calcCostPerGuest(double total, int guests)
{
    return total / guests;
}

//PURPOSE - find the cheapest pizza quote
//INPUTS - quotes - the quotes of the pizza place
//OUTPUTS - RETURNS the INDEX of the cheapest quote (0,
// 1, or 2). Use if statements and no loop

int findCheapest(double quotes[3])
{
    int cheapest = 0; // assuming the first quite is the cheapest
    if (quotes[1] < quotes[0])
    {
        cheapest = 1;
    }

    if (quotes[2] < quotes[cheapest])
    {
        cheapest = 2;
    }
    return cheapest;
}

//PURPOSE - find the average price of the quotes
//INPUTS - quotes - the quotes of the pizza place
//OUTPUTS - RETURNS the average of the three quotes
double calcAverageQuote(double quotes[3])
{
return (quotes[0] + quotes[1] + quotes[2]) / 3;
}


//PURPOSE - print the quotes of each of the shops
//INPUTS - shops - the pizza shop name
//        quotes - the quotes of the pizza shop
//OUTPUTS - PRINTS each shop’s name and quote. Use printMoneyLine for each one
void printQuotes(string shopNames[], double quotes[])
{
    cout << shopNames[0] << ":    $" << quotes[0] << endl;
    cout << shopNames[1] << ":   $" << quotes[1] << endl;
    cout << shopNames[2] << ":     $" << quotes[2] << endl;
}

//PURPOSE - apply the coupon discount
//INPUTS - &subtotal -
//OUTPUTS - TAKES the coupon percentage off the subtotal, in place.
void applyCoupon(double &subtotal, double couponPercent)
{
    double couponReduction = 0.0;
    couponReduction = (couponPercent/100) * subtotal;
    subtotal = subtotal - couponReduction;

}


//PURPOSE - finds out if the price is within the budget
//INPUTS - total - the total price
//        budget - the budget for the order
//OUTPUTS - RETURNS true if the total is no more than the budget
bool isWithinBudget(double total, double budget)
{
    if (total>budget)
    {
        return false;
    }
    if (total<budget)
    {
        return true;
    }
}



