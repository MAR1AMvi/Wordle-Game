#include<bits/stdc++.h>
using namespace std;

class WordleGame{
private:
    string WordsBank[20] ={"BREAK","TIGER","SWEET","KNIFE","ALIVE","CHEAP","RIGHT","WRITE","PLACE","CLASS","CHEAT","HOUSE","SOUND","VIDEO","PULSE","VALUE","RIVER","CHECK","CANDY","SPORT"};
    string SecretWord ;
    int tries;
   

public:
 int space[5] = {0,0,0,0,0};
WordleGame(){
    tries =1;
    SecretWord = RandomWord();
   
}

string RandomWord(){
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<>dist(1,20);
    int x =dist(gen);
    
    SecretWord= WordsBank[x-1];
    return SecretWord ;
}
string UPPERcase(string userWord){
    for(char &c : userWord){
        c = toupper((unsigned char)c);
    } 
    return userWord;
}

bool checkAll(string userWord){
    int cnt=0;
    string tempsec =SecretWord;
    char check[5] = {'X','X','X','X','X'};
    for (int i = 0 ; i<5 ; i++){
        if (userWord[i]==tempsec[i]){
            check[i]='R'; //right guess
            space[i]++;
            tempsec[i]='*';
        }
    }
    for (int i = 0 ; i<5 ; i++){
        if (check[i]!='R'){
            for(int j =0 ; j<5 ; j++){
                if(userWord[i]==tempsec[j] ){
                    check[i]='H'; // half guess
                }
            }    
        }
    }

    cout<< "Your Guess : ";
    for (int i =0 ; i< 5 ; i++){
        if (check[i]=='R'){
             cout<<" ["<< userWord[i]<<"] ";
             cnt++;
        }
        else if (check[i]=='H'){
            cout<<" ("<< userWord[i]<<") ";
        }
        else {
              cout<<"  "<< userWord[i]<<"  ";
        }
   }
   cout << endl;
   cout << "The Word : " ;
   for (int i =0 ; i< 5 ; i++){
    if(check[i]=='R' ||space[i]>0){
        cout << "  "<< SecretWord[i]<<"  ";
    }
    else {
        cout << "  _  ";
    }
   }
   cout << endl;


   if (cnt==5){
    return 1;
   }
   return 0;
   
}
void Win(int t){
    cout << "YOU WIN AT THE "<< t << " TRY !!"<< endl;
}
void lose(){
    cout << "You Didn't Get it Right ): "<< endl;
    cout << "DO you want to know it >~< !!"<<endl;
    cout << "if yes enter 1 if no enter 2"<< endl;
    int n ;
    cin >> n;
    if (n==1){
        cout << "it's '"<< SecretWord<< "'"<< endl;
    }
    else {
        return;
    }
}

void Welcome(){
    cout << "==============================================="<< endl;
    cout << "|          WELCOME TO WORDLE GAME             |"<< endl;
    cout << "==============================================="<< endl;
    cout << "Guess the 5-letter word in max 6 tries "<< endl;
    cout << "--> [A] means RIGHT place & RIGHT letter !!"<< endl;
    cout << "--> (A) means WRONG place & RIGHT letter !"<< endl;
    cout << "-->  A means WRONG place & WRONG letter ): "<< endl;
    cout << "-----------------------------------------------"<< endl;
}
int getTries(){
    return tries;
}
void Play(){

    Welcome();
    int t =getTries();
    while (t<=6){
    cout <<t<< ". Enter Your Guess : ";
    string userWord;
    cin>> userWord ;
    while(userWord.length()!=5){
        cout << "please enter 5-letters word "<<endl; 
        cin>> userWord ;
    } 
   
    string u =  UPPERcase(userWord);
    if(checkAll(u)==1) {
        Win(t);
        return;
    }
    t++;
    }
    lose();
    return ;
}

};

int main(){
    WordleGame h;
    h.Play();
}
