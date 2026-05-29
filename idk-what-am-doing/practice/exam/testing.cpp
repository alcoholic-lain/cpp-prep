#include "testing.h"
#include <iostream>
#include <fstream>
#include "robot.h"
#include "mission.h"
#include "drone.h"
#include "usine.h"
using namespace std;


void testRobotDeclarations() {
    cout << "\n=== Testing Robot Declarations ===" << endl;
    
    // Test 1: Default constructor
    cout << "\n1. Default Constructor:" << endl;
    Robot r0;
    cout << "   r0 created successfully" << endl;
    
    // Test 2: Multi-parameter constructor
    cout << "\n2. Multi-parameter Constructor:" << endl;
    Robot r1("Robot_1", 10.5f, 20.3f, 3);
    cout << "   Libelle: " << r1.getLibelle() << endl;
    cout << "   Position: (" << r1.getX() << ", " << r1.getY() << ")" << endl;
    cout << "   Max missions: " << r1.getNbmax() << endl;
    
    // Test 3: Copy constructor
    cout << "\n3. Copy Constructor:" << endl;
    Robot r2 = r1;  // Uses copy constructor
    cout << "   r2 copied from r1" << endl;
    cout << "   r2 Libelle: " << r2.getLibelle() << endl;
    cout << "   r2 Position: (" << r2.getX() << ", " << r2.getY() << ")" << endl;
    
    // Test 4: Assignment operator
    cout << "\n4. Assignment Operator:" << endl;
    Robot r3("Robot_3", 5.0f, 15.0f, 5);
    r3 = r1;  // Uses assignment operator
    cout << "   r3 assigned from r1" << endl;
    cout << "   r3 Libelle: " << r3.getLibelle() << endl;
    cout << "   r3 Position: (" << r3.getX() << ", " << r3.getY() << ")" << endl;
    
    // Test 5: operator+= with Mission
    cout << "\n5. operator+= with Mission:" << endl;
    Mission m1;
    m1.setId(101);
    cout << "   Adding mission with ID: " << m1.getId() << endl;
    r1 += m1;
    cout << "   Mission added to r1" << endl;
    
    Mission m2;
    m2.setId(102);
    cout << "   Adding mission with ID: " << m2.getId() << endl;
    r1 += m2;
    cout << "   Mission added to r1" << endl;
    
    // Test 6: Edge case - Full table
    cout << "\n6. Edge Case - Full Table:" << endl;
    Robot r_full("Robot_Full", 0.0f, 0.0f, 2);  // Max 2 missions
    cout << "   Created robot with max 2 missions" << endl;
    
    Mission m3;
    m3.setId(201);
    cout << "   Adding mission 1 with ID: " << m3.getId() << endl;
    r_full += m3;
    
    Mission m4;
    m4.setId(202);
    cout << "   Adding mission 2 with ID: " << m4.getId() << endl;
    r_full += m4;
    
    Mission m5;
    m5.setId(203);
    cout << "   Attempting to add mission 3 with ID: " << m5.getId() << " (should fail):" << endl;
    r_full += m5;  // This should print "tab est complet !"
    
    // Test 7: Copy constructor with temporary (rvalue)
    cout << "\n7. Copy Constructor with Temporary (Rvalue):" << endl;
    cout << "   Creating copy from temporary robot:" << endl;
    Robot r_from_temp = Robot("TempBot", 5.5f, 10.0f, 2);
    cout << "   r_from_temp Libelle: " << r_from_temp.getLibelle() << endl;
    cout << "   r_from_temp Position: (" << r_from_temp.getX() << ", " << r_from_temp.getY() << ")" << endl;
    cout << "   Successfully copied from temporary (requires const reference!)" << endl;
    
    cout << "\n=== All Tests Completed Successfully ===" << endl;
}

void testDroneDeclarations() {
    cout << "\n=== Testing Drone Declarations ===" << endl;
    
    // Test 1: Default constructor
    cout << "\n1. Default Constructor:" << endl;
    Drone d0;
    cout << "   d0 created successfully" << endl;
    cout << "   d0 Etat: " << d0.getEtat() << " (0=ground, 1=flight)" << endl;
    cout << "   Total drones: " << d0.getDc() << endl;
    
    // Test 2: Multi-parameter constructor
    cout << "\n2. Multi-parameter Constructor:" << endl;
    Drone d1("Drone_1", 5.0f, 10.0f, 2, 0);
    cout << "   Libelle: " << d1.getLibelle() << endl;
    cout << "   Position: (" << d1.getX() << ", " << d1.getY() << ")" << endl;
    cout << "   Etat: " << d1.getEtat() << endl;
    cout << "   Total drones: " << d1.getDc() << endl;
    
    // Test 3: Set Etat (state)
    cout << "\n3. Setting Etat (state):" << endl;
    d1.setEtat(1);  // Put in flight
    cout << "   d1 Etat changed to: " << d1.getEtat() << " (1=flight)" << endl;
    
    // Test 4: Copy constructor
    cout << "\n4. Copy Constructor:" << endl;
    Drone d2 = d1;
    cout << "   d2 copied from d1" << endl;
    cout << "   d2 Libelle: " << d2.getLibelle() << endl;
    cout << "   d2 Etat: " << d2.getEtat() << endl;
    cout << "   Total drones after copy: " << d2.getDc() << endl;
    
    // Test 5: operator+= with Mission
    cout << "\n5. operator+= with Mission:" << endl;
    Mission m1;
    m1.setId(501);
    cout << "   Adding mission with ID: " << m1.getId() << " to d1" << endl;
    d1 += m1;
    cout << "   Mission added to d1" << endl;
    
    cout << "\n=== Drone Tests Completed Successfully ===" << endl;
}

void testUsineDeclarations() {
    cout << "\n=== Testing Usine Declarations ===" << endl;

    // ----------------------------------------------------------------
    // 1. ajouterR — add unique robots
    // ----------------------------------------------------------------
    cout << "\n1. ajouterR — Adding unique robots:" << endl;
    Usine u;
    Robot *r1 = new Robot("Alpha", 0.0f, 0.0f, 3);
    Robot *r2 = new Robot("Beta",  5.0f, 5.0f, 2);
    u.ajouterR(r1);
    cout << "   'Alpha' added successfully" << endl;
    u.ajouterR(r2);
    cout << "   'Beta'  added successfully" << endl;

    // Edge case: duplicate robot
    cout << "\n1b. ajouterR — Duplicate robot (should warn):" << endl;
    Robot *r1_dup = new Robot("Alpha", 1.0f, 1.0f, 1);
    u.ajouterR(r1_dup);   // expects "robot deja exist"
    delete r1_dup;

    // ----------------------------------------------------------------
    // 2. ajouterD — add unique drones
    // ----------------------------------------------------------------
    cout << "\n2. ajouterD — Adding unique drones:" << endl;
    Drone *d1 = new Drone("Drone_A", 1.0f, 2.0f, 2, 0);
    Drone *d2 = new Drone("Drone_B", 3.0f, 4.0f, 1, 0);
    u.ajouterD(d1);
    cout << "   'Drone_A' added successfully" << endl;
    u.ajouterD(d2);
    cout << "   'Drone_B' added successfully" << endl;

    // Edge case: duplicate drone
    cout << "\n2b. ajouterD — Duplicate drone (should warn):" << endl;
    Drone *d1_dup = new Drone("Drone_A", 9.0f, 9.0f, 1, 0);
    u.ajouterD(d1_dup);   // expects "drone deja exist"
    delete d1_dup;

    // Edge case: drone libelle collides with a robot libelle
    cout << "\n2c. ajouterD — Drone with same libelle as existing robot (should warn):" << endl;
    Drone *d_clash = new Drone("Alpha", 0.0f, 0.0f, 1, 0);
    u.ajouterD(d_clash);  // "Alpha" already in TR as Robot
    delete d_clash;

    // ----------------------------------------------------------------
    // 3. ajouter (Mission) — add unique missions
    // ----------------------------------------------------------------
    cout << "\n3. ajouter(Mission) — Adding unique missions:" << endl;
    Mission m1, m2, m3;
    m1.setId(10); m1.setX(1.0f); m1.setY(2.0f);
    m2.setId(20); m2.setX(3.0f); m2.setY(4.0f);
    m3.setId(30); m3.setX(5.0f); m3.setY(6.0f);
    u.ajouter(m1);
    cout << "   Mission id=10 added" << endl;
    u.ajouter(m2);
    cout << "   Mission id=20 added" << endl;
    u.ajouter(m3);
    cout << "   Mission id=30 added" << endl;

    // Edge case: duplicate mission id
    cout << "\n3b. ajouter(Mission) — Duplicate mission id (should warn):" << endl;
    Mission m1_dup; m1_dup.setId(10);
    u.ajouter(m1_dup);   // expects error message

    // Edge case: mission with id == 0 (forbidden)
    cout << "\n3c. ajouter(Mission) — Mission with id=0 (should warn):" << endl;
    Mission m_zero; m_zero.setId(0);
    u.ajouter(m_zero);   // expects error message

    // ----------------------------------------------------------------
    // 4. affecter — assign mission to robot by libelle
    // ----------------------------------------------------------------
    cout << "\n4. affecter — Assigning missions to robots:" << endl;
    u.affecter("Alpha", 10);
    cout << "   Mission 10 assigned to 'Alpha'" << endl;
    u.affecter("Alpha", 20);
    cout << "   Mission 20 assigned to 'Alpha'" << endl;
    u.affecter("Beta", 30);
    cout << "   Mission 30 assigned to 'Beta'" << endl;

    // Edge case: robot does not exist
    cout << "\n4b. affecter — Robot does not exist (should warn):" << endl;
    u.affecter("Ghost", 10);   // expects error

    // Edge case: mission does not exist
    cout << "\n4c. affecter — Mission does not exist (should warn):" << endl;
    u.affecter("Alpha", 999);  // expects error

    // Edge case: robot's tab is full (Alpha has max=3; fill it up then overflow)
    cout << "\n4d. affecter — Robot tab full (should warn on 4th assign):" << endl;
    u.affecter("Alpha", 30);   // 3rd slot used
    Mission m4; m4.setId(40); u.ajouter(m4);
    u.affecter("Alpha", 40);   // 4th → "tab est complet !"

    // ----------------------------------------------------------------
    // 5. deplacer — move robot by (dx, dy)
    // ----------------------------------------------------------------
    cout << "\n5. deplacer — Moving a robot:" << endl;
    cout << "   'Beta' initial pos (5,5)" << endl;
    u.deplacer("Beta", 3.0f, 4.0f);
    cout << "   'Beta' moved by (3,4) -> new pos should be (8,9): ("
         << r2->getX() << "," << r2->getY() << ")" << endl;

    // Edge case: robot does not exist
    cout << "\n5b. deplacer — Robot does not exist (should warn):" << endl;
    u.deplacer("Ghost", 1.0f, 1.0f);  // expects error

    // Edge case: deplacer drone (ground) — sets etat to 1
    cout << "\n5c. deplacer — Drone on ground, should take off (etat->1):" << endl;
    cout << "   'Drone_A' etat before: " << d1->getEtat() << endl;
    u.deplacer("Drone_A", 2.0f, 2.0f);
    cout << "   'Drone_A' etat after:  " << d1->getEtat()
         << " (expected 1)" << endl;

    // Edge case: deplacer drone already in flight — exception caught internally
    cout << "\n5d. deplacer — Drone already in flight (exception, should warn):" << endl;
    u.deplacer("Drone_A", 1.0f, 1.0f);  // etat==1 → throws "drone est deja en vol"

    // ----------------------------------------------------------------
    // 6. sauvegarder — write drones-in-flight to file
    // ----------------------------------------------------------------
    cout << "\n6. sauvegarder — Saving drone info to file:" << endl;
    // Put Drone_B in flight first so we have something meaningful
    u.deplacer("Drone_B", 1.0f, 0.0f);
    cout << "   'Drone_B' moved (now in flight)" << endl;
    string fname = "drones_output.txt";
    u.sauvegarder(fname);
    cout << "   File '" << fname << "' written." << endl;
    // Read it back and print
    u.lirefichier(fname);

    // Edge case: no drones in flight (fresh usine)
    cout << "\n6b. sauvegarder — No drones in flight (empty flight list):" << endl;
    Usine u2;
    Drone *d_ground = new Drone("GroundDrone", 0.0f, 0.0f, 1, 0);
    u2.ajouterD(d_ground);
    string fname2 = "drones_empty.txt";
    u2.sauvegarder(fname2);
    cout << "   File '" << fname2 << "' written (should list no drone libelles)." << endl;
    u.lirefichier(fname2);

    cout << "\n=== Usine Tests Completed ===" << endl;

    // cleanup heap robots/drones owned by u (u2)
    // (in a real setup you'd use smart pointers; here we leave it to OS)
}

void testing() {
    //testRobotDeclarations();
    //testDroneDeclarations();
    testUsineDeclarations();
}
