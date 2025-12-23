#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// ---------- BASE CLASS ----------
class Room {
protected:
    string description;

public:
    Room(string desc) {
        description = desc;
    }

    virtual bool solvePuzzle() = 0;

    void showDescription() {
        cout << "\n" << description << endl;
    }
};

// ---------- ROOM 1 ----------
class Room1 : public Room {
public:
    Room1() : Room("Room 1: You see a table and a locked drawer.") {}

    bool solvePuzzle() {
        cout << "What is 5 + 5 ? ";
        int ans;
        cin >> ans;
         if (cin.fail()) {   // ❗ input is not a number
        cin.clear();    // clear error state
        cin.ignore(1000, '\n'); // remove wrong input
        cout << "❌ Invalid input! Please enter a number.\n";
        return false;
    }

    


        if (ans == 10) {
            cout << "Correct! You got the key.\n";
            return true;
        } else {
            cout << "Wrong answer!\n";
            return false;
        }
    }
};
  


// ---------- ROOM 2 ----------
class Room2 : public Room {
public:
    Room2() : Room("Room 2: A door with a number keypad.") {}

    bool solvePuzzle() {
        cout << "Enter the 3-digit code: ";
        int code;
        cin >> code;
           if (cin.fail()) {   // ❗ input is not a number
        cin.clear();    // clear error state
        cin.ignore(1000, '\n'); // remove wrong input
        cout << "❌ Invalid input! Please enter a number.\n";
        return false;
    }

        if (code == 123) {
            cout << "Door unlocked!\n";
            return true;
        } else {
            cout << "Incorrect code!\n";
            return false;
        }
    }
};

//-----------Room 3---------- 

class Room3 : public Room {
public:
    Room3() : Room("Room 1: You see a table and a locked drawer.") {}

    bool solvePuzzle() {
        cout << "What is 5 + 3 ? ";
        int ans;
        cin >> ans;
         if (cin.fail()) {   // ❗ input is not a number
        cin.clear();    // clear error state
        cin.ignore(1000, '\n'); // remove wrong input
        cout << "❌ Invalid input! Please enter a number.\n";
        return false;
    }

        if (ans == 8) {
            cout << "Correct! You got the key.\n";
            return true;
        } else {
            cout << "Wrong answer!\n";
            return false;
        }
    }
};

//------------Room 4---------

class Room4 : public Room {
public:
    Room4() : Room("Room 4: complete the sequence") {}

    bool solvePuzzle() {
        cout << "2,4,8,16,32, ? ";
        int ans;
        cin >> ans;
         if (cin.fail()) {   // ❗ input is not a number
        cin.clear();    // clear error state
        cin.ignore(1000, '\n'); // remove wrong input
        cout << "❌ Invalid input! Please enter a number.\n";
        return false;
    }

        if (ans == 64) {
            cout << "Correct! You got the key.\n";
            return true;
        } else {
            cout << "Wrong answer!\n";
            return false;
        }
    }
};
class Room5 : public Room {
public:
    Room5() : Room("Room 1: You see a table and a locked drawer.") {}

    bool solvePuzzle() {
        cout << "What is 5 * 5 ? ";
        int ans;
        cin >> ans;
         if (cin.fail()) {   // ❗ input is not a number
        cin.clear();    // clear error state
        cin.ignore(1000, '\n'); // remove wrong input
        cout << "❌ Invalid input! Please enter a number.\n";
        return false;
    }

        if (ans == 25) {
            cout << "Correct! You got the key.\n";
            return true;
        } else {
            cout << "Wrong answer!\n";
            return false;
        }
    }
};
  
// ---------- FINAL ROOM ----------
class FinalRoom : public Room {
public:
    FinalRoom() : Room("Final Room: One last challenge!") {}

    bool solvePuzzle() {
        cout << "Riddle: I have keys but no locks. I have space but no room.\n";
        cout << "Answer: ";
        string answer;
        cin >> answer;

        if (answer == "keyboard" || answer == "Keyboard") {
            cout << "Correct! You escaped 🎉\n";
            return true;
        } else {
            cout << "Wrong answer!\n";
            return false;
        }
    }
};

// ---------- AUTHENTICATION ----------
class Auth {
public:
    bool signup() {
         ofstream file("game.txt",ios::app);
         string username;
         string password;
        cout << "Create Username: ";
         cin >> username;
      
    
        
         cout << "Create Password: ";
        cin >> password;
     
    
      file << username<< " " << password << endl;
        file.close();

        cout << "Signup successful!\n";
        return true;
    }

    bool login() {
        ifstream file("game.txt");
        string username, password;
        string u, p;

        cout << "Username: ";
        cin >> username;
        cout << "Password: ";
        cin >> password;

        while (file >> u >> p) {
            if (u == username && p == password) {
                cout << "Login successful!\n";
                file.close();
                return true;
            }
        }

        file.close();
        cout << "Invalid credentials!\n";
        return false;
    }
};

// ---------- GAME CLASS ----------
class Game {
public:
    void start() {
        cout << "\n=== ESCAPE ROOM GAME ===\n";
            string choice;
           
            do{
        Room* rooms[6];
        rooms[0] = new Room1();
        rooms[1] = new Room2();
        rooms[2] = new Room3();
        rooms[3] = new Room4();
         rooms[4] = new Room5();
        rooms[5] = new FinalRoom();
            int score=0;
              bool gameover = false;
        for (int i = 0; i < 6 &&!gameover; i++) {
            rooms[i]->showDescription();
            int attempts=3;
            while(attempts>0){
                if(rooms[i]->solvePuzzle()){
                    
                     score +=10;
                       cout<<"score is = "<<score<<endl;
                        break;
                }
                --attempts;
                cout<<"remaining attempts = "<<attempts<<endl;
                 score -=10;
                 
                cout<<"score is = "<<score<<endl;
                 if(attempts==0){
            cout<<"you failed the game"<<endl;
            gameover=true;
            break;
          }
            }
         
        }

      if(!gameover){
        cout << "\n🏁 GAME OVER – YOU WON!\n";
      } 
        for (int i = 0; i < 6; i++) {
            delete rooms[i];
           
        }
         cout<<"enter y to restart and e to exit";
         cin>>choice;
    }while(choice=="Y" || choice=="y");
    }
};

// ---------- MAIN ----------
int main() {
     Auth auth;
    Game game;
    int choice;

    while (true) {
        cout << "\n1. Sign Up\n2. Login\n3. Exit\nChoose: ";
        cin >> choice;
          if (cin.fail()) {   // ❗ input is not a number
        cin.clear();    // clear error state
        cin.ignore(1000, '\n'); // remove wrong input
        cout << "❌ Invalid input! Please enter a number.\n";
        continue;
    }
        if (choice == 1) {
            auth.signup();
            game.start();
        }
        else if (choice == 2) {
            char retry;
            do {
                if (auth.login()) {
                    game.start();
                    break;
                } else {
                      
                    cout << "Try again? ( enter y to try again/and n to go back to Menue): ";
                    cin >> retry;
                
                   
                }
            } while (retry == 'y' || retry == 'Y');
        }
        else if (choice == 3) {
            cout << "Goodbye!\n";
            break;
        }
        else {
            cout << "Invalid choice!\n";
        }
    }

    return 0;
}
