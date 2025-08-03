#include <iostream>
#include <cstdlib>   
#include <ctime>    
using namespace std;
int main() 
{
    srand(static_cast<unsigned int>(time(0)));
    int numberOfDice;
    int rollCount = 0;
    char userChoice;
    cout<<"Welcome to the Dice Rolling Simulator!\n";
    cout<<"Enter the number of dice to roll: ";
    cin>>numberOfDice;
    do {
        cout<<"\nRolling "<<numberOfDice<<"dice...\n";
        for (int i=1; i<=numberOfDice; ++i) {
            int die=rand()%6+1; 
            cout<<"Die "<<i<<":"<<die<<endl;
        }
        rollCount++; 
        cout<<"\nDo you want to roll again? (y/n): ";
        cin>>userChoice;
    }
    while (userChoice == 'y' || userChoice == 'Y');
    cout<<"\nYou rolled the dice "<<rollCount<<" times during this session.\n";
    cout<<"Thanks for playing! ??\n";
    return 0;
}
