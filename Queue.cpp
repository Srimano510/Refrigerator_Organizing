#include<iostream>
using namespace std;
class Priority{
        private:
                int size;
                struct Expiry{
                        int exp_day;
                        string Prod;
                }Queue[300];
                int heap_size;

                void Swap(struct Expiry *x,struct Expiry *y){
                        struct Expiry temp = *x;
                        *x = *y;
                        *y = temp;
                }

                void heapify(int i,int n){
                        int Child;
                        struct Expiry Tmp;

                        for(Tmp = Queue[i];LeftChild(i) < n;i=Child){
                                Child = LeftChild(i);
                        if(Child != n-1 && Queue[Child+1].exp_day < Queue[Child].exp_day){
                                Child++;
                        }
                        if(Tmp.exp_day > Queue[Child].exp_day){
                                Queue[i] = Queue[Child];
                        }
                        else{
                                break;
                                }
                        }
                        Queue[i] = Tmp;
                }


        public:
                Priority(int a){
                        size = a;
                        heap_size = 0;
                        for(int i=0;i<size;i++){
                                Queue[i].exp_day=-1;
                                Queue[i].Prod = "";
                        }
                }

                void insert(int no_days, string prod) {
                        int i = heap_size;
                        Queue[i].exp_day = no_days;
                        Queue[i].Prod = prod;
                        heap_size++;

                        while (i > 0) {
                                int parent = (i - 1) / 2;
                                if(Queue[parent].exp_day > Queue[i].exp_day){
                                        swap(Queue[parent], Queue[i]);
                                        i = parent;
                                }
                                else{
                                    break;
                                }
                        }
                }

                void remove_exp(string prod,int q){
                        for(int j=0;j<q;j++){
                                int i;
                                for(i=0;i<heap_size;i++){
                                        if(Queue[i].Prod == prod){
                                                break;
                                        }
                                }

                                if(i == heap_size)return;
                                        Queue[i] = Queue[heap_size-1];
                                        heap_size--;
                                        heapify(i,heap_size);
                                }
                        }

                void display(){
                        int i = 0,n=1;
                        cout<<"Products Expiring Today:"<<endl;
                        while(i<heap_size){
                                if(Queue[i].exp_day == 0){
                                cout<<n<<". "<<Queue[i].Prod<<endl;
                                n++;
                                }
                        i++;
                        }
                        if(n==1){
                                cout<<"No Products Expire Today\n";
                        }
                        cout<<endl;
                        int count=0;
                        cout<<"Products Expiring Tomorrow:"<<endl;
                        n=1;
                        while(count<heap_size){
                                if(Queue[count].exp_day == 1){
                                        cout<<n<<". "<<Queue[count].Prod<<endl;
                                        n++;
                                }
                                count++;
                        }
                        if(n==1){
                                cout<<"No Products Expire Tomorrow\n";
                        }

                        return ;
                }
};

