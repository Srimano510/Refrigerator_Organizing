#include<iostream>
#include<ctype.h>
#include<ctime>
#define LeftChild(x) 2*x+1
#include "Queue.cpp"
#include "Hash.cpp"
using namespace std;

int main()
{
	Priority q(300);
	Hash Freezer(52,&q);
	Hash Side(78,&q);
	Hash Main(130,&q);
	int outer_loop = 0;
	int inner_loop;
	while(outer_loop==0){
		char choice;
		cout<<"Store Products or Retrieve Products(s-Store,r-Retrieve,d-Display Expiring Products):";
		cin>>choice;
		switch(choice){
			case 's': //Store Products
			case 'S':
				inner_loop = 0;
				while(inner_loop == 0){
				char comp;
				cout<<"Enter Compartment(f - Freezer, s - Side Compartment, m - Main Compartment, # - To exit Input Mode):"<<endl;
				cin>>comp;
				switch(comp){
					case 'f':
					case 'F':
						Freezer.input();
						break;
					case 's':
					case 'S':
						Side.input();
						break;
					case 'm':
					case 'M':
						Main.input();
						break;
					case '#':
						cout<<"Exited from Input Mode"<<endl;
						inner_loop = -1;
						break;
					default:
						cout<<"Invalid Input.";
						break;
					}
				}
				break;
			case 'r': //Retrieve Products 	
			case 'R':{
					 int loop=0,a=1,yes;
					 while(loop==0){
						string prod;
						if(a){
							cin.ignore();
						}
						a = 1;
						yes = 0;
						cout<<"Enter Product Name(# - To Exit from Retrieve Mode):";
						getline(cin,prod);
						if(prod == "#"){
							loop = -1;
							cout<<"Exited from Retrieve Mode"<<endl;
						}
						else{
							prod[0] = toupper(prod[0]);
							if(output(Freezer,prod)){cout<<prod<<" is in Freezer Compartment"<<endl;
							if(retrieve(Freezer,prod))cout<<"Retrieved"<<endl;yes=1;}
	
							if(output(Main,prod)){cout<<prod<<" is in Main Compartment"<<endl;
							if(retrieve(Main,prod))cout<<"Retrieved"<<endl;yes=1;}
					
							if(output(Side,prod)){cout<<prod<<" is in Side Compartment"<<endl;
							if(retrieve(Side,prod))cout<<"Retrieved"<<endl;yes=1;}

							else if(!yes){
								cout<<prod<<" is not in any Compartment"<<endl;
								a = 0;
							}
						}
				 	}
				 }
				 break;
			case 'd'://Display
			case 'D':
				 q.display();
				 break;
			default:
				break;
		}
	}
	return 0;
}
