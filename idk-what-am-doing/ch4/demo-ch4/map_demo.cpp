#include "map_demo.h"
#include <iostream>
#include <map>
using namespace std;

void showmap(map<string,int> &m){
    for(map<string,int>::iterator it = m.begin();it!=m.end();++it){
        cout <<"["<<it->first<<","<<it->second<<"]"<<endl;
    };
};

void map_demo() {
    map<string,int> mdc ; // month day count
    mdc["jan"]=31;
    mdc["feb"]=28;
    mdc["mar"]=31;


    cout << "feb has "<< mdc["feb"] <<" days"<<endl;


    showmap(mdc);
    cout <<"adding apr..."<<endl;
    mdc["apr"]=30;
    showmap(mdc); // they ara alphabetically ordered




    
};
