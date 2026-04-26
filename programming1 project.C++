#include<iostream>
#include<cstring>
#include<fstream>
using namespace std;
struct Students
{
    char name[41];
    int ID;
    char NID[20];
    double Grades[5];
    int Credits[5];
    double GPA;
};
const int Max=1000;
int n;
void Read_Data (Students STD [])
{
    ifstream fin("abc.TXT");
    
    if (!fin.is_open()) 
    {
        cerr << "Error: Unable to open file!" << endl;
        return;
    }
    fin >> n; 
    n=n;

    for (int i = 0; i < n; i++) {
        fin >> STD[i].name;
        fin >> STD[i].ID;
        fin >> STD[i].NID;

        
        for (int j = 0; j < 5; j++) {
            fin >> STD[i].Grades[j];
        }

    
        for (int j = 0; j < 5; j++) {
            fin >> STD[i].Credits[j];
        }

        
        int TC = 0;      
        double Sum = 0;   

        for (int j = 0; j < 5; j++) {
            TC += STD[i].Credits[j];
            Sum += STD[i].Grades[j] * STD[i].Credits[j];
        }

        if (TC != 0) {
            STD[i].GPA = Sum / TC;
        } else {
            STD[i].GPA = 0; 
        }
    }

    fin.close();

}

void Write_Data(Students STD[])
{
    ofstream fout("abc.TXT");
    fout<<n<<endl;
    for (int i=0;i<n;i++)
    {
        fout<<STD[i].name<<" ";
        fout<<STD[i].ID<<" ";
        fout<<STD[i].NID<<" ";
        for(int j=0;j<5;j++) 
        {
            fout<<STD[i].Grades[j]<<" ";
        }    
        for(int j=0;j<5;j++)
        {
            fout<<STD[i].Credits [j]<<" ";
        }
        fout<<endl; 
    }
    fout.close(  );

}
void Display_Students (Students STD[ ])
{
    for (int i=0;i<n;i++)
    {
        cout<<" student:"<< i+1<<":";
        cout<<"  Name:"<<STD[i].name;
        cout<<"  ID:"<<STD[i].ID<<endl;
        cout<<"  National ID:"<< STD[i].NID<<endl;
        cout<<"  GPAs:";
        for(int j=0;j<5;j++) cout<<STD[i].Grades[j]<<" ";
        cout<<"  student credits hours:";
        for(int j=0;j<5;j++)
        {
            cout<<STD[i].Credits[j]<<" ";
        }
        cout<<"  Total GPA :"<<STD[i].GPA<<endl;
        cout<<endl;
    }
}
void Add_Student(Students STD[])
{
   if (n== Max)
   {
    cout<< "Our department is full we cannot add any student \n)";
   }
   else
   {
        cout<<"Enter Student name:";
        cin>> STD[ n ].name;
        cout<<" Enter Student ID:";
        cin>>STD[n].ID;
        cout<<" Enter Student Grades:";
        for (int j=0;j<5;j++) cin>>STD[n].Grades[j];
        cout<<"Enter credit hrs:";
        for(int j=0;j<5;j++) cin>> STD[n].Credits [j];
        double sum=0;
        int C=0;
        for(int i=0;i<5;i++)
        {
            sum+=STD[n].Grades[i]*STD[n].Credits[i];
            C+=STD[n].Credits[i];

        }
        STD[n].GPA=sum/C;

    }
    n++;
    Write_Data(STD);

}
void Remove_Student(Students STD[])
{
    char stname [100];
    cout<<"Enter name of student to be removed :";
    cin.getline(stname,100);
    int i=0;
    while(strcmp (STD[i].name, stname)!=0 && i<n)
    {
        i++;
    }    
    if(i==n)
    {
        cout<< stname <<"this student is not found \n";
    }
    else
    {
        for(int j=i+1;j<n;j++) STD[j-1]=STD[j];
    }
    n--;
    Write_Data(STD);
}

void Modify_Student(Students STD[])
{
    int num,choice;
    cout<<"enter the student number you want to modify: ";
    cout<<"choose which data item you want to modify: ";
    cout<<"\n 1.Modify name"<<"\n 2.Modify ID"<<"\n 3.Modify NID"<<"\n 4.Modify Grades"<<endl;
    cin>>choice;
    switch(choice)
    {
        case 1:char Modified_Name[41];
               cout<<"enter the new name: ";cin.getline(Modified_Name,41);
               strcpy(STD[num-1].name,Modified_Name);
               break;
        case 2:cout<<"enter the new ID: ";
               cin>>STD[num-1].ID;
               break;
        case 3:char Modified_NID[20];
               cout<<"enter new national id: ";
               cin>>Modified_NID;
               strcpy(STD[num-1].NID,Modified_NID);
               break;
        case 4:cout<<"enter the new grades: ";
               for(int i=0;i<5;i++)
               {
                cin>>STD[num-1].Grades[i];

               }
               double sum=0;
               int C=0;
               for(int i=0;i<5;i++)
               {
                sum+=STD[num-1].Grades[i]*STD[num-1].Credits[i];
                C+=STD[num-1].Credits[i];

               }
               STD[num-1].GPA=sum/C;
               break;
        

    }
    Write_Data(STD);
    Display_Students(STD);

}
void Search_By_ID(Students STD[])
{
   
    int Required_ID;
    bool found=false;
    cout<<"Enter Id you want to search ";
    cin>> Required_ID;
    for(int i=0;i<n;i++)
    {
        if (Required_ID==STD[i].ID)
        {
            found=true;
            cout<<"student name:"<<STD[i].name;
            cout<<" student.ID:"<<STD[i].ID;
            cout<<" student national id:"<<STD[i].NID;
            cout<<" student.Grades:";
            for(int j=0;j<5;j++)
            {
                cout<<STD[i].Grades[j];
            }
            cout<<"student GPA:"<<STD[i].GPA;
            break;
        }
    }
    if(!found) cout<<"ID not found!Please try again"; 
}
void Search_By_Name(Students STD[])
{
    char Target_Name[41];
    cout<<"ente a name to search: ";
    cin.getline(Target_Name,41);
    bool found=false;
    for(int i=0;i<n;i++)
    {
        if (strcmp(STD[i].name,Target_Name ) == 0)
        {
            found=true;
            cout<<"student name:"<<STD[i].name;
            cout<<" student.ID:"<<STD[i].ID;
            cout<<" student national id:"<<STD[i].NID;
            cout<<" student.Grades:";
            for(int j=0;j<5;j++)
            {
                cout<<STD[i].Grades[j];
            }
            cout<<"student GPA:"<<STD[i].GPA;
            break;

        }
    }
    if(!found) cout<<"Name not found! please try again";
}
void Sort_By_Name(Students STD[])
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (strcmp(STD[j].name, STD[i].name) < 0)  // Compare names
            {
                swap(STD[i], STD[j]);  // Swap entire structs
            }
        }
    }
}
void Sort_By_GPA(Students STD[])
{
    for(int i=0;i<n-1;i++)
    {
        for(int j=i+1;j<n;j++)
        {
            if(STD[j].GPA>STD[i].GPA)
            {
                swap(STD[i],STD[j]);
            }
        }
    }
    Write_Data(STD);
    Display_Students(STD);
    
}
void Study_Plan(Students STD[])
{
    cout << "===== SIMPLE STUDY PLAN =====" << endl;
    
    for (int i = 0; i < n; i++)
    {
        cout << "\nStudent: " << STD[i].name << " (GPA: " << STD[i].GPA << ")\n";
        
        if (STD[i].GPA >= 3.5)
            cout << "  - Priority: HIGH\n  - Action: Take advanced courses.\n";
        else if (STD[i].GPA >= 2.5)
            cout << "  - Priority: MEDIUM\n  - Action: Keep working, ask for help if needed.\n";
        else
            cout << "  - Priority: LOW\n  - Action: Meet with a tutor ASAP.\n";
    }
}

int main()
{
    int choice;
    Students STD[Max];
    Read_Data(STD);
    
    do
    {
        cout<<"\n 1.Display Students info"<<"\n 2.Add a new student"<<"\n 3.Remove a student"<<"\n 4.Modify Student data items"
        <<"\n 5.search for students by id"<<"\n 6.search for students by name"
        <<"\n 7.sort students by name"<<"\n 8.sort students by total score"<<"\n 9.retrieve study plan for specific studies";
        cout<<"\nchoose what you want to do";
        cin>>choice;
        if(choice<1||choice>9)
        {
            cout<<"error! your choices must be between 1 and 10.Please try again";
        }
        else
        {
            switch(choice)
            {
                case 1: Display_Students(STD); break;
                case 2: Add_Student(STD); break;
                case 3: Remove_Student(STD); break;
                case 4: Modify_Student(STD); break;
                case 5: Search_By_ID(STD); break;
                case 6: Search_By_Name(STD); break;
                case 7: Sort_By_Name(STD); break;
                case 8: Sort_By_GPA(STD); break;
                case 9: Study_Plan(STD); break;
            }
        }
    } while (choice!=0);
    
   
    return 0;
}
