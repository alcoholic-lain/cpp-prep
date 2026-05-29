#include "list_demo.h"
#include <iostream>
#include <list>
using namespace std;

list<int>::iterator searchlist(list<int> &tab,int x){
    for(list<int>::iterator it = tab.begin();it != tab.end();++it){
        if(*it==x){
            return it;
        }
    }
    return tab.end();
}




void showlist(list<int> &tab){
    cout << "{";
    if(tab.begin()!=tab.end()){
        for(list<int>::iterator it = tab.begin(); it != tab.end()  ;++it){
            if(it==tab.begin()){cout << *it ;}else{cout <<","<< *it ;}
        }
    }else{
        cout<<" ";
    }
    cout<<"}" <<endl;

}


void list_demo() {
    list<int> tab;
    tab.push_back(1);
    tab.push_back(2);
    tab.push_back(4);
    tab.push_front(0);


    cout<< "searching for 3 :" << (searchlist(tab,3) != tab.end() ? "found" : "not found" )<<endl;
    cout<< "searching for 4 :" << (searchlist(tab,4) != tab.end() ? "found" : "not found" )<<endl;


    //tab.insert(searchlist(tab,2),3); // insert will inster before the index not after it
    tab.insert(searchlist(tab,4),3);


    // lists are kinda bad when it's comes to crud , no positioning you have to make that on yourown 



    showlist(tab);

    // errasing stuff
    tab.erase(searchlist(tab,2));

    showlist(tab);
    // errasing the whole list
    list<int>::iterator it = tab.begin();
    while(it!=tab.end()){
        it = tab.erase(it);
        // also erase subtables if exist
    };

    showlist(tab);
    
    
};
