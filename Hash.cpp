class Hash{
        private:
                int size;
                int each;
                struct product{
                        string name;
                        int quantity;
                }s[130];
                Priority *P_Queue;

                bool isLeap(int year){
                        return ((year%4 == 0 && year%100 != 0) || (year%400 == 0));
                }

        public:
                Hash(int size,Priority *global_queue){
                        each = size/26;
                        this->size = size;
                        for(int i=0;i<size;i++){
                                s[i].name = "";
                                s[i].quantity = 0;
                        }
                        P_Queue = global_queue;
                }

                int Insert_Position(string temp){
                        char c = temp[0];
                        c = tolower(c);
                        int t = each*(c-'a');
                        while(s[t].name != "" && s[t].name != "Deleted"){
                                if(s[t].name == temp){
                                        return t%size;
                                }
                                t++;
                        }

                        cout<<t<<endl;
                        return t%size;
                }

                int Output_Position(string temp){
                        char c = temp[0];
                        c = tolower(c);
                        int t = each*(c-'a');
                        while(s[t].name != ""){
                                if(s[t].name == temp){
                                        return t%size;
                                }
                                t++;
                        }
                        return -1;
                }

                int Date_Conversion(int e_date,int e_month,int e_year){
                        time_t s = time(0);
                        tm *local_time = localtime(&s);
                        int date = local_time->tm_mday;
                        int mon = local_time->tm_mon+1;
                        int year = local_time->tm_year+1900;
                        int monthDays[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
                        int days = 0;

                        for(int i = year;i < e_year;i++){
                                days += isLeap(i) ? 366:365;
                        }

                        for(int i = 1;i<e_month;i++){
                                days += monthDays[i-1];
                                if(i==2 && isLeap(e_year)) days += 1;
                        }

                        for(int i = 1;i<mon;i++){
                                days -= monthDays[i-1];
                                if(i==2 && isLeap(year)) days -= 1;
                        }

                        days += e_date - date;
                        cout<<"Number of Days:"<<days<<endl;
                        return days;
                }


                void input(){
                        string temp;
                        char a;
                        int category;
                        cout<<"Enter Category(1-Vegetables and Fruits,2-Dairy,3-Meat and Seafoods,4-Beverages,5-Cooked Food or Leftovers):";
                        cin>>category;
                        cin.ignore();
                        cout<<"Enter Product Name:";
                        getline(cin,temp);
                        temp[0] = toupper(temp[0]);
                        int position = Insert_Position(temp);
                        s[position].name = temp;
                        int quant=0;
                        switch(category){
                                case 2:
                                case 4:
                                        cout<<"Enter Quantity:";
                                        cin>>quant;
                                        s[position].quantity += quant;
                                        for(int i=0;i<quant;i++){
                                                int day,mon,yr;
                                                cout<<"Enter Expiry Date:(dd/mm/yyyy)";
                                                cin>>day;
                                                cin.ignore()>>mon;
                                                cin.ignore()>>yr;
                                                if(day<0||day>31||mon<0||mon>12)cout<<"Invalid Date\n";
                                                else{
                                                        int no_days = Date_Conversion(day,mon,yr);
                                                        if(no_days < 0)cout<<"Product Already Expired\n";
                                                        else{P_Queue->insert(no_days,temp);}
                                                }
                                        }
                                        break;
				case 1:{
					cout<<"Enter Quantity(in grams):";
					cin>>quant;
					s[position].quantity += quant;
					int no_days = 7;
					cout<<"Number of Days: "<<no_days<<endl;
					P_Queue->insert(no_days,temp);
					break;
				       }
				case 3:{
				       cout<<"Enter Quantity:(in grams)";
				       cin>>quant;
				       s[position].quantity += quant;
				       int no_days = 3;
				       cout<<"Number of Days: "<<no_days<<endl;
				       P_Queue->insert(no_days,temp);
				       break;
				       }
                                default:{
                                        cout<<"Enter Quantity:";
                                        cin>>quant;
                                        s[position].quantity += quant;
					int no_days = 2;
					cout<<"Number of Days: "<<no_days<<endl;
					P_Queue->insert(no_days,temp);
					break;
					}

                        }
                }

                friend bool output(Hash &h,string);
                friend bool retrieve(Hash &h,string);
};

bool output(Hash &h,string prod){
        int pos = h.Output_Position(prod);
        if(pos == -1){
                return false;
        }
        else if(h.s[pos].name == prod){
                return true;
        }
        return false;
}

bool retrieve(Hash &h, string prod){
        int pos = h.Output_Position(prod);
        if(pos == -1){
                return false;
        }

        else if(h.s[pos].name == prod){
                int close = 0;
                while(close != -1){
                cout<<"Enter Quantity to Retrieve:";
                int q;
                cin>>q;
                if(h.s[pos].quantity - q < 0){cout<<"Product does not have that much Quantity Left!! \nRemaining Quantity:"<<h.s[pos].quantity<<endl;}
                else{
                        if(h.s[pos].quantity!=0){
                                h.s[pos].quantity = h.s[pos].quantity - q;
                                h.P_Queue->remove_exp(prod,q);
                                cout<<"Remaining Quantity:"<<h.s[pos].quantity<<endl;
                                if(h.s[pos].quantity == 0){
                                        h.s[pos].name = "Deleted";
                                        close = -1;
                                        }
                                return true;
                                }
                        }
                }
        }
        return true;
}

