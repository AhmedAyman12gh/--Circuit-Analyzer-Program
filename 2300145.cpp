#include"bits/stdc++.h"
using namespace std;
#define nl "\n"
 int err1(queue <char> qe);   // if there is "wrong description" , this function returns 1                          

 string number(queue<char> &qe , string t );    // this function returns the value of resistance as string 
  
 float R_P( queue<char> &qe ,  float &f , int &n); // this function calculates the parallel Resistances

 float R_S( queue<char> &qe ,  float &f , int &n); // this function calculates the series Resistances

 int main(){
     int n=0;// varible as counter to know if there is "incorrect input"
    float f=0;   // this variable will hold the total resistance

    string s; getline(cin,s);  

    queue<char>qe;        // i will store the store in the string into the queue , because i will use the queue instead of the string     
    for (int i = 0; i < s.size(); i++) qe.push(s[i]);

    if (err1(qe)) return 0;       // if the return of the function "err1(qe)" = 1  it means that there is  "wrong description" and the code will end
    

    else if (qe.front()=='p'||qe.front()=='P'){ // if the connections will start in parallel

      qe.pop(); f=R_P(qe,f,n); // remove the first element "p" and call the function

       if (f==0)cout<<"Incorrect Input"; //if f=0 , there is "Incorrect Input"
       else  cout<< "The total resistance = "<<f;  // the output = the equivalent resistance 
    }

    else if (qe.front()=='s'||qe.front()=='S'){ // if the connections will start in series
      qe.pop(); f=R_S(qe,f,n);

       if (f==0)cout<<"Incorrect Input"; // if f=0 , there is "Incorrect Input"
       else cout<< "The total resistance = "<<f;  // the output = the equivalent resistance
      
    }
     return 0;
} 

int err1(queue <char> qe){ //Step by step, go through the elements and make sure there is no case causing "Wrong Description"
while (!qe.empty())  
{
  if (qe.front()!='e' && qe.front()!='S' && qe.front()!='s' && qe.front()!='P' && qe.front()!='p' && qe.front()!=' ' && qe.front()!='.'&& qe.front()!=',')
{
     if (qe.front()>57)   
     {

        cout<<"Wrong Description";    // if there is element make all conditions true, the output will be "Wrong Description"
         return 1;
     }
     else if (qe.front()<48)
     {
        cout<<"Wrong Description";
        return 1;
     }  
     
}
qe.pop(); // after each test is fished, i will clear the element
}
return 0;
}

string number(queue<char> &qe , string t ){           // {4.34 2} the function returns 4.34 as string
 
    if ((qe.front()<=57 && qe.front()>=48) || qe.front()=='.' ){  // if the front.qe is number or . ,the condition will be true

         t+= qe.front();  // i store the element in this string
         qe.pop();       // remove the elment 
         return number(qe,t); // make recursion to repeat the process again
}
    else{ return t ; } // when the front.qe = " " space it will return the number as string like 4.34
}

float R_S( queue<char> &qe ,  float &f, int &n ){   //Step by step, go through the elements

   if (qe.front()==' '||qe.front()==',') {qe.pop(); return R_S(qe,f,n);  } // in the first remove the space if it is exist
  
   else if (qe.front()=='e') { // if the element = e , the function will end and return the total resistance if n>=1
    qe.pop(); // remove the element
    if (n>=1 && f>0) return f; else return 0; // if n<1 ,there is "incorrect input" 
   }
   else if (qe.front()<=57 && qe.front()>=48 || qe.front()=='.' ) // if the element is 'number' or . , we will call the function "number" to get the number as string and convert the string to float  and add it to "f", then make recursion again
   {
     string t1;
     t1=number(qe,t1);   f+=stod(t1);   n++;/*with every process add one to check if there is " incorrect input" */    return R_S(qe,f,n);
   }
   // if the element = 'p' or 's' we call the function and make recursion  again. 
   // we create f1 istead f to make sure that "f" be correct
   else if (qe.front()=='p'||qe.front()=='P'){ qe.pop(); float f1=0;int m=0; f+=R_P(qe,f1,m);if(f1==0){return 0;}  n++;  return R_S(qe,f,n);}
   else if (qe.front()=='s'||qe.front()=='S'){ qe.pop(); float f1=0;int m=0; f+=R_S(qe,f1,m);if(f1==0){return 0;}  n++;  return R_S(qe,f,n);} 
   return f;

}

float R_P( queue<char> &qe ,  float &f , int &n  ){ 

  
   if (qe.front()==' '||qe.front()==',') {qe.pop(); return R_P(qe,f,n); } // in the first remove the space if it is exist

   else if (qe.front()=='e') { // if the element = e , the function will end and return the total resistance if n>=2
    qe.pop();
    if (n>=2) return 1/f; 
    else return 0;             // if n<2 ,there is "incorrect input"
   }

   else if (qe.front()<=57 && qe.front()>=48 || qe.front()=='.' )  // if the element is 'number' or . , we will call the function "number" to get the number as string and convert the string to float  and add 1/number it to "f", then make recursion again
   {
     string t1,t2;
     t1=number(qe,t1); f+=(float)1/stod(t1); n++;/*with every process add one to check if there is " incorrect input" */ return R_P(qe,f,n);
   }
   // if the element = 'p' or 's' we call the function and make recursion  again. 
   // we create f1 istead f to make sure that "f" be correct 
   else if (qe.front()=='s' || qe.front()=='S') {qe.pop(); float f1=0; int m=0; f+=(float)1/R_S(qe,f1,m); if(f1==0){return 0;} n++;  return R_P(qe,f,n); }
   else if (qe.front()=='p' || qe.front()=='P') {qe.pop(); float f1=0; int m=0; f+=(float)1/R_P(qe,f1,m); if(f1==0){return 0;} n++;  return R_P(qe,f,n);}
   return 1/f ;

}