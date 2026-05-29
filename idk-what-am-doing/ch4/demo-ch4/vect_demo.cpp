#include "vect_demo.h"
#include <iostream>
#include <vector>
using namespace std;




void showtab(vector<int> &tab){
    for(vector<int>::iterator it = tab.begin() ; it != tab.end() ; ++it ){
        cout << *it << " ";
    }
    cout << endl;
}


vector<int>::iterator search(vector<int> &tab,int x){
    for(vector<int>::iterator it = tab.begin() ; it!=tab.end();++it){
        if(*it == x){
            return it;
        }
    }
    return tab.end();
}

void vect_demo() {
    vector<int> tab;
    tab.push_back(1);
    tab.push_back(2);
    tab.push_back(3);


    showtab(tab);
    cout << "*tab.begin() : "<< *tab.begin() << endl;

    cout << "tab[1] : " << tab[1] << endl;
    cout << "tab.at(2) : " << tab.at(2) << endl;


    //searching for 4
    cout << endl <<"searching for 4 : "<< *search(tab,4) << endl ;

    // searching for 2
    vector<int>::iterator res = search(tab,2);
    cout << "searching for 2 :"<< *res << endl;
    cout <<"res pos : "<< search(tab,2) - tab.begin() << endl;
    
    
    tab.insert(tab.begin(),0);
    tab.insert(tab.begin(),-1);
    tab.insert(tab.begin(),-2);

    showtab(tab);
    

    //cout <<"res pos : "<< distance(tab.begin(), res) << endl; // this shows up random number
    cout <<"expected pos : "<< (search(tab,2)!=tab.end() ? search(tab,2) - tab.begin() : -1) << endl;


    // ok now let's try adding sth in the middle

    //tab[2].insert(67);
    //tab[2].push_back(67);
    //tab.insert(tab.begin(2),67);
    tab.insert(tab.begin() + 2,67);

    // is there no easier way ?
    // answer : no 


    //let's change stuff 
    tab[1]=69;
    *(tab.end() - 1) = 23;
    showtab(tab);


    // ok let's remove stuff


    tab.pop_back();
    // [-2 69 0 1 2 23] -> [-2 -1 67 0 1 2]
    showtab(tab);

    // remove sth in the middle ?
    //search(tab,67).pop(); no 
    tab.erase(search(tab,67));

    tab.erase(tab.begin() + 1); // removes -1

    tab.erase(tab.end() - 1); // should remove 2


    showtab(tab);


    
}
