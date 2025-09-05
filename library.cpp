#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
using namespace std;


class Book{
    public:
    int Id;
    string Author;
    string Title;

    void Input(){
        cout<<" enter book ID";
        cin>>Id;
        cin.ignore();
        cout<<"enter Author's name";
        getline(cin, Author);
        cout<<" enter book title\n";
        getline(cin, Title);
    }
    void display() const{
        cout<<left <<setw(10) <<Id <<setw(20) <<Author <<setw(30) <<Title <<"\n";
    }
};
void addBook(){
    Book b;
    b.Input();
    ofstream fout("library.txt", ios::app);
    fout<<b.Id <<"|" <<b.Author <<"|" <<b.Title <<"\n";
    fout.close();
    cout<<"\n book added successfully";
}

void viewBook(){
    ifstream fin("library.txt");
    if(!fin){
        cout<<" book not found\n";
        return;
    }
    cout<<left <<setw(10) <<"ID" <<setw(20) <<"Author" <<setw(30) <<"Title";
    cout<<"------------------------------------------------------------\n";

    string line;
    while(getline (fin, line)){
        int Id;
        string Author;
        string Title;
        size_t p1= line.find("|");
        size_t p2= line.find("|", p1+1);

        Id= stoi(line.substr(0, p1));
            Title= line.substr(p1 + 1, p2-p1-1);
            Author= line.substr(p2 + 1);

            Book b= {Id, Title, Author};
            b.display();
    }
    fin.close();
   
}

void searchBook(){
    int searchId;
    cout<<" search book by Id\n";
    cin>>searchId;

    string line;
    ifstream fin("library.txt");
    bool found=false;

    while(getline (fin, line)){
        int Id;
        string Author, Title;
        size_t p1= line.find("|");
        size_t p2= line.find("|", p2+1);

        Id= stoi(line.substr(0,p1));
        Author= line.substr(p2+1);
        Title= line.substr(p1+1,p2-p1-1);

        if(Id==searchId){
            cout<<"\nBook found\n";
            cout<<"ID " <<Id <<"Author " <<Author <<"Title " <<Title <<"\n";
            found=true;
            break;
        }else{
            cout<<" not found\n";
        }
        fin.close();
    }   
}

void DeleteBook(){
    int deletedId;
    cout <<" enter book Id to get the book deleted\n";
    cin>>deletedId;

    ifstream fin("libary.txt");
    ofstream temp("temp.txt");

    string line;
    bool deleted= false;

    while(getline (fin, line)){
        int Id;
        string Author;
        string Title;

        size_t p1=line.find("|");
        size_t p2= line.find("|", p2+1);

        Id= stoi(line.substr(0, p1));
        Author= line.substr(p2+1);
        Title= line.substr(p1+1, p2-p1-1);

        if(Id != deletedId){
            temp <<"ID " <<Id <<"Author " <<Author <<" Title " <<Title <<"\n";
        }else{
            deleted=true;
        }
        
    }
    fin.close();
    temp.close();

    remove("library.txt");
    rename("temp.txt", "libary.txt");

    if(deleted){
        cout<<"deleted successfully\n";
    }else{
        cout<<" book not found\n";
    }

}
// Delete book by ID
void deleteBook() {
    int deleteId;
    cout << "Enter Book ID to delete: ";
    cin >> deleteId;

    ifstream fin("library.txt");
    ofstream temp("temp.txt");

    string line;
    bool deleted = false;

    while (getline(fin, line)) {
        int id;
        string title, author;
        size_t p1 = line.find("|");
        size_t p2 = line.find("|", p1 + 1);

        id = stoi(line.substr(0, p1));
        title = line.substr(p1 + 1, p2 - p1 - 1);
        author = line.substr(p2 + 1);

        if (id != deleteId) {
            temp << id << "|" << title << "|" << author << "\n";
        } else {
            deleted = true;
        }
       
    }

    fin.close();
    temp.close();

    remove("library.txt");
    rename("temp.txt", "library.txt");

    if (deleted) cout << "Book deleted successfully!\n";
    else cout << "Book not found!\n";
}
int main(){
    return 0;
}
