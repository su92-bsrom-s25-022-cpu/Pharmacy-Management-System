#include<iostream>
// fstream library for file handling
#include<fstream>
using namespace std;
// Structure of branch node
struct branch{
    string branchName;
    string location;
    string adminName;
};
// Globally defined
branch branches[100];
int branchCount=0;
// Save the branch in csv file
void savenewbranch()
{
    ofstream file("branches.csv");
    file<<branchCount<<endl;
    for(int i=0; i<branchCount; i++)
	{
        file<<branches[i].branchName<<","<<branches[i].location<<","<<branches[i].adminName<<endl;
    }
    file.close();
}
// File se Branch wapis Load karna
void loadBranches()
{
    ifstream file("branches.csv");
    // if file is not created
	if(!file)
    {
    	return;
	}
    file>>branchCount;
    file.ignore(); // Pehli line ka Enter saaf karo

    for (int i=0; i<branchCount; i++)
	{
        getline(file, branches[i].branchName,','); // comma tak parho
        getline(file, branches[i].location,','); // comma tak parho
        getline(file, branches[i].adminName); // line khatam tak parho
    }
    file.close();
}
// Display all branches
void displayBranches() {
    cout << "\n--- Sari Branches ---\n";
    cout<<"Branch Name | Location | Branch Admin Name"<<endl;
    cout<<"------------------------------------------"<<endl;
    for (int i=0; i<branchCount; i++)
	{
        cout<<i+1<<". "<<branches[i].branchName<<" | "<<branches[i].location<<" | "<<branches[i].adminName<<endl;
    }
}
// Branch Delete karna
void deleteBranch()
{
    displayBranches();
    int num;
    cout<<"Write the branch number which you want to delete: ";
    cin>>num;
    cin.ignore();
    num = num - 1; // User 1 likhega, computer 0 samjhega
    for (int i=num; i<branchCount-1; i++)
	{
        branches[i]=branches[i+1];
    }
    branchCount--;
    savenewbranch();
    cout<<"Branch delete ho gayi!";
}
// Start medicine link list & functions
struct medicine {
    string name;
    string formula;
    int price;
    int stock;
    string branchName;
    medicine* next; // Agli medicine ka pata
};
medicine* head = NULL; // Pehli medicine
string currentBranch; // Jo branch abhi khuli hai
void saveMedicines();
void loadMedicines();

// Staff ka structure
struct staff {
    string staffName;
    string branchName; // Kis branch ka staff hai
};
staff staffs[100]; // Sare staff
int staffCount = 0;
string currentStaff; // Jo staff abhi login hai

// Naam ko Small karna - taake Panadol / panadol / PANADOL sab aik ho jayen
string toSmall(string s) {
    for (int i = 0; i < s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + 32; // Capital ko Small banao
        }
    }
    return s;
}
// Medicine Add karna - Linked List me
void addMedicine()
{
    medicine* newNode = new medicine(); // Nayi Node banao

    cout << "Medicine Name: ";
    getline(cin, newNode->name);
    cout << "Formula: ";
    getline(cin, newNode->formula);
    cout << "Price: ";
    cin >> newNode->price;
    cout << "Stock: ";
    cin >> newNode->stock;
    cin.ignore(); // Price/Stock ke baad wala Enter saaf karo
    newNode->branchName = currentBranch;

    newNode->next = head; // Nayi Node ka next = purani pehli wali
    head = newNode; // Ab nayi wali pehli ho gayi

    cout << "Medicine add ho gayi!";
    saveMedicines();
}
// Sari Medicines dikhana - Linked List ko ghumana
void displayMedicines()
{
    cout << "\n--- Sari Medicines ---\n";
    cout << "Name | Formula | Price | Stock" << endl;
    cout << "--------------------------------" << endl;

    medicine* temp = head; // Pehli se shuru karo

    while (temp != NULL) 
	{ // Jab tak NULL na aa jaye
    	if (toSmall(temp->branchName) == toSmall(currentBranch))
		{
    		cout << temp->name << " | "<< temp->formula << " | "<< temp->price << " | "<< temp->stock << endl;
    	}
    temp = temp->next; // Agli pe chale jao
}
}
// Medicine Delete karna - Naam se
void deleteMedicine()
{
    displayMedicines();
    string delName;
    cout << "Konsi Medicine delete karni hai? Naam likho: ";
    getline(cin, delName);

    medicine* temp = head;
    medicine* prev = NULL;

    // Dhoondo kahan hai
    while (temp != NULL && !(toSmall(temp->name) == toSmall(delName) && toSmall(temp->branchName) == toSmall(currentBranch)))
	{
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        cout << "Medicine nahi mili!";
        return;
    }
    // Agar pehli wali hai
    if (prev == NULL) {
        head = temp->next;
    }
    // Agar beech / aakhri wali hai
    else {
        prev->next = temp->next;
    }
    delete temp;
    cout << "Medicine delete ho gayi!";
    saveMedicines();
}
// Medicine Update karna
void updateMedicine() {
    displayMedicines();
    string upName;
    cout << "Konsi Medicine update karni hai? Naam likho: ";
    getline(cin, upName);

    medicine* temp = head;

    // Dhoondo
    while (temp != NULL && !(toSmall(temp->name) == toSmall(upName) && toSmall(temp->branchName) == toSmall(currentBranch)))
	{
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Medicine nahi mili!";
        return;
    }

    cout << "Nayi Price: ";
    cin >> temp->price;
    cout << "Naya Stock: ";
    cin >> temp->stock;
    cin.ignore();

    saveMedicines();
    cout << "Medicine update ho gayi!";
}
// Medicine Search karna
void searchMedicine() {
    string searchName;
    cout << "Konsi Medicine dhoondni hai? Naam likho: ";
    getline(cin, searchName);

    medicine* temp = head;

    // Ghoom ke dhoondo
    while (temp != NULL && !(toSmall(temp->name) == toSmall(searchName) && toSmall(temp->branchName) == toSmall(currentBranch)))
	{
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Medicine nahi mili!";
    } else {
        cout << "\n--- Medicine Mil Gayi ---\n";
        cout << "Name: " << temp->name << endl;
        cout << "Formula: " << temp->formula << endl;
        cout << "Price: " << temp->price << endl;
        cout << "Stock: " << temp->stock << endl;
    }
}
// Medicines ko File me Save karna
void saveMedicines() {
    ofstream file("medicines.csv");
    medicine* temp = head;
    while (temp != NULL)
	{
        file << temp->name << ","<< temp->formula << ","<< temp->price << ","<< temp->stock << ","<< temp->branchName << endl;
        temp = temp->next;
    }
    file.close();
}
// File se Medicines wapis Load karna
void loadMedicines() {
    ifstream file("medicines.csv");
    if (!file) return;

    string n, f, b;
    int p, s;
    char comma;

    while (getline(file, n, ',')) {
        getline(file, f, ',');
        file >> p >> comma >> s >> comma;
        getline(file, b);

        medicine* newNode = new medicine();
        newNode->name = n;
        newNode->formula = f;
        newNode->price = p;
        newNode->stock = s; 
        newNode->branchName = b;
        newNode->next = head;
        head = newNode;
    }
    file.close();
}
// Staff ko file me save karna
void saveStaff() {
    ofstream file("staff.csv");
    file << staffCount << endl;
    for (int i = 0; i < staffCount; i++) {
        file << staffs[i].staffName << "," << staffs[i].branchName << endl;
    }
    file.close();
}
// File se staff wapis load karna
void loadStaff() {
    ifstream file("staff.csv");
    if (!file) return;
    file >> staffCount;
    file.ignore();
    for (int i = 0; i < staffCount; i++) {
        getline(file, staffs[i].staffName, ',');
        getline(file, staffs[i].branchName);
    }
    file.close();
}
// Staff add karna - Branch Admin karega
void addStaff() {
    cout << "Staff Name: ";
    getline(cin, staffs[staffCount].staffName);
    staffs[staffCount].branchName = currentBranch;
    staffCount++;
    saveStaff();
    cout << "Staff add ho gaya!";
}
// Staff dhoondna - milay to number, na milay to -1
int findStaff(string name, string branch) {
    for (int i = 0; i < staffCount; i++) {
        if (toSmall(staffs[i].staffName) == toSmall(name) && toSmall(staffs[i].branchName) == toSmall(branch)) {
            return i;
        }
    }
    return -1;
}
// Staff remove karna - Branch Admin karega
void removeStaff() {
    string delName;
    cout << "Kis staff ko remove karna hai? Naam likho: ";
    getline(cin, delName);

    int found = findStaff(delName, currentBranch);
    if (found == -1) {
        cout << "Staff nahi mila!";
        return;
    }
    for (int i = found; i < staffCount - 1; i++) {
        staffs[i] = staffs[i + 1];
    }
    staffCount--;
    saveStaff();
    cout << "Staff remove ho gaya!";
}
// Stock renew karna - Staff karega
void renewStock()
{
    displayMedicines();
    string name;
    cout << "Kis medicine ka stock barhana hai? Naam likho: ";
    getline(cin, name);

    medicine* temp = head;
    while (temp != NULL && !(toSmall(temp->name) == toSmall(name) && toSmall(temp->branchName) == toSmall(currentBranch))) {
        temp = temp->next;
    }
    if (temp == NULL) {
        cout << "Medicine nahi mili!";
        return;
    }
    int qty;
    cout << "Kitna stock aur add karna hai? ";
    cin >> qty;
    cin.ignore();
    temp->stock = temp->stock + qty;
    saveMedicines();
    cout << "Stock renew ho gaya! Naya stock: " << temp->stock;
}
// Bill banana - Staff karega, stock khud kam hoga
void makeBill() {
    string billName[10];
    int billPrice[10], billQty[10], billTotal[10];
    int billCount = 0;
    int grandTotal = 0;
    char more;

    do {
        displayMedicines();
        string name;
        cout << "Medicine Name likho: ";
        getline(cin, name);

        medicine* temp = head;
        while (temp != NULL && !(toSmall(temp->name) == toSmall(name) && toSmall(temp->branchName) == toSmall(currentBranch))) {
            temp = temp->next;
        }
        if (temp == NULL) {
            cout << "Medicine nahi mili!\n";
        } else {
            int qty;
            cout << "Quantity: ";
            cin >> qty;
            cin.ignore();
            if (qty > temp->stock) {
                cout << "Itna stock nahi hai! Sirf " << temp->stock << " hai.\n";
            } else {
                temp->stock = temp->stock - qty;
                billName[billCount] = temp->name;
                billPrice[billCount] = temp->price;
                billQty[billCount] = qty;
                billTotal[billCount] = temp->price * qty;
                grandTotal = grandTotal + billTotal[billCount];
                billCount++;
                cout << "Bill me add ho gayi!\n";
            }
        }
        cout << "Aur medicine add karni hai? (y/n): ";
        cin >> more;
        cin.ignore();
    } while ((more == 'y' || more == 'Y') && billCount < 10);

    if (billCount == 0) {
        cout << "Bill khaali hai!";
        return;
    }
    saveMedicines();

    // Branch ki location dhoondo
    string loc = "";
    for (int i = 0; i < branchCount; i++) {
        if (toSmall(branches[i].branchName) == toSmall(currentBranch)) {
            loc = branches[i].location;
        }
    }

    cout << "\n**************************************************\n";
    cout << "*                                                *\n";
    cout << "*              REHMAT PHARMACY                   *\n";
    cout << "*          Sehat Ka Bharosa, Har Branch          *\n";
    cout << "*                                                *\n";
    cout << "**************************************************\n";
    cout << "  Branch   : " << currentBranch << endl;
    cout << "  Location : " << loc << endl;
    cout << "  Staff    : " << currentStaff << endl;
    cout << "--------------------------------------------------\n";
    cout << "  Medicine          Price    Qty      Total\n";
    cout << "--------------------------------------------------\n";
    for (int i = 0; i < billCount; i++) {
        cout << "  " << billName[i] << "\t\t" << billPrice[i] << "\t" << billQty[i] << "\t" << billTotal[i] << endl;
    }
    cout << "--------------------------------------------------\n";
    cout << "                         GRAND TOTAL : " << grandTotal << endl;
    cout << "**************************************************\n";
    cout << "*                                                *\n";
    cout << "*        Thank You For Visiting Us!              *\n";
    cout << "*        Customer Support: 0328-4461097          *\n";
    cout << "*                                                *\n";
    cout << "**************************************************\n";
}
// Customer search - sari branches me dhoondo
void customerSearch() {
    string searchName, myLocation;
    cout << "Konsi Medicine chahiye? Naam likho: ";
    getline(cin, searchName);
    cout << "Tum kis area/city me ho? ";
    getline(cin, myLocation);

    // Pehle check karo, tumhari location me hai ya nahi
    medicine* temp = head;
    int foundNear = 0;
    int foundTotal = 0;
    while (temp != NULL) {
        if (toSmall(temp->name) == toSmall(searchName)) {
            foundTotal++;
            string loc = "";
            for (int i = 0; i < branchCount; i++) {
                if (toSmall(branches[i].branchName) == toSmall(temp->branchName)) {
                    loc = branches[i].location;
                }
            }
            if (toSmall(loc).find(toSmall(myLocation)) != -1) {
                foundNear++;
            }
        }
        temp = temp->next;
    }

    if (foundTotal == 0) {
        cout << "Medicine kisi branch me nahi mili!";
        return;
    }
    if (foundNear == 0) {
        cout << "\nTumhari location me nahi hai, lekin in branches me hai:\n";
    }

    // Ab dikhao - kareeb wali hai to sirf wohi, nahi to sari
    temp = head;
    while (temp != NULL) {
        if (toSmall(temp->name) == toSmall(searchName)) {
            string loc = "";
            for (int i = 0; i < branchCount; i++) {
                if (toSmall(branches[i].branchName) == toSmall(temp->branchName)) {
                    loc = branches[i].location;
                }
            }
            int isNear = 0;
            if (toSmall(loc).find(toSmall(myLocation)) != -1) {
                isNear = 1;
            }
            if (foundNear == 0 || isNear == 1) {
                cout << "\n--- Medicine Mil Gayi ---\n";
                cout << "Name: " << temp->name << endl;
                cout << "Formula: " << temp->formula << endl;
                cout << "Price: " << temp->price << endl;
                cout << "Stock: " << temp->stock << endl;
                cout << "Branch: " << temp->branchName << endl;
                cout << "Location: " << loc << endl;
                if (isNear == 1) {
                    cout << "*** Ye branch tumhare kareeb hai! ***\n";
                }
            }
        }
        temp = temp->next;
    }
}
// Customer support call
void customerSupport() {
    cout << "\n**************************************************\n";
    cout << "*                                                *\n";
    cout << "*            CUSTOMER SUPPORT                    *\n";
    cout << "*                                                *\n";
    cout << "**************************************************\n";
    cout << "  Call Karo : 0328-4461097\n";
    cout << "  Timing    : Subah 9 se Raat 11 tak\n";
    cout << "  Masla ho to is number par call kar ke\n";
    cout << "  medicine, branch ya bill ki maloomat ky liya call karain.\n";
    cout << "**************************************************\n";
}
// Program ka main Function
int main() {
    loadBranches();
    loadMedicines();
    loadStaff();
    int mainChoice;

    do {
        cout << "\n--- Rehmat Pharmacy ---\n";
        cout << "1. Main Admin\n";
        cout << "2. Branch Admin\n";
        cout << "3. Staff\n";
        cout << "4. Customer\n";
        cout << "5. Exit\n";
        cout << "Choice: ";
        cin >> mainChoice;
        cin.ignore();

        // ===== 1. MAIN ADMIN =====
        if (mainChoice == 1) {
            int adminChoice;
            do {
                cout << "\n--- Main Admin ---\n";
                cout << "1. Branch Add Karo\n";
                cout << "2. Sari Branches Dekho\n";
                cout << "3. Branch Delete Karo\n";
                cout << "4. Wapis Jao\n";
                cout << "Choice: ";
                cin >> adminChoice;
                cin.ignore();

                if (adminChoice == 1) {
                    cout << "Branch Name: ";
                    getline(cin, branches[branchCount].branchName);
                    cout << "Location: ";
                    getline(cin, branches[branchCount].location);
                    cout << "Admin Name: ";
                    getline(cin, branches[branchCount].adminName);
                    branchCount++;
                    savenewbranch();
                    cout << "Save ho gaya!\n";
                }
                else if (adminChoice == 2) {
                    displayBranches();
                }
                else if (adminChoice == 3) {
                    deleteBranch();
                }
            } while (adminChoice != 4);
        }

        // ===== 2. BRANCH ADMIN =====
        else if (mainChoice == 2) {
            string myBranch;
            cout << "Kis Branch ka Admin ho? Branch Name likho: ";
            getline(cin, myBranch);

            // Check karo Branch hai ya nahi
            int found = -1;
            for (int i = 0; i < branchCount; i++) {
                if (toSmall(branches[i].branchName) == toSmall(myBranch)) {
                    found = i;
                    break;
                }
            }

            if (found == -1) {
                cout << "Ye Branch nahi mili!";
            } else {
            	currentBranch = branches[found].branchName;
                cout << "Welcome! " << branches[found].branchName << " Branch Admin\n";
                int branchChoice;
                do {
                    cout << "\n--- Branch Admin - " << branches[found].branchName << " ---\n";
                    cout << "1. Medicine Add Karo\n";
                    cout << "2. Medicines Dekho\n";
                    cout << "3. Medicine Delete Karo\n";
                    cout << "4. Medicine Update Karo\n";
                    cout << "5. Medicine Search Karo\n";
					cout << "6. Staff Add Karo\n";
					cout << "7. Staff Remove Karo\n";
					cout << "8. Wapis Jao\n";
                    cout << "Choice: ";
                    cin >> branchChoice;
                    cin.ignore();

                    if (branchChoice == 1) addMedicine();
                    else if (branchChoice == 2) displayMedicines();
                    else if (branchChoice == 3) deleteMedicine();
                    else if (branchChoice == 4) updateMedicine();
                    else if (branchChoice == 5) searchMedicine();
                    else if (branchChoice == 6) addStaff();
					else if (branchChoice == 7) removeStaff();

                } while (branchChoice != 8);
            }
        }

        // ===== 3. STAFF =====
else if (mainChoice == 3) {
    string myBranch, myName;
    cout << "Kis Branch ke Staff ho? Branch Name likho: ";
    getline(cin, myBranch);
    cout << "Apna Naam likho: ";
    getline(cin, myName);

    int found = findStaff(myName, myBranch);

    if (found == -1) {
        cout << "Staff nahi mila! Naam ya Branch ghalat hai.";
    } else {
        currentBranch = staffs[found].branchName;
        currentStaff = staffs[found].staffName;
        cout << "Welcome! " << currentStaff << "\n";
        int staffChoice;
        do {
            cout << "\n--- Staff - " << currentBranch << " ---\n";
            cout << "1. Medicines Dekho\n";
			cout << "2. Medicine Search Karo\n";
			cout << "3. Medicine Add Karo\n";
			cout << "4. Price Update Karo\n";
			cout << "5. Stock Renew Karo\n";
			cout << "6. Bill Banao\n";
			cout << "7. Wapis Jao\n";
            cout << "Choice: ";
            cin >> staffChoice;
            cin.ignore();

            if (staffChoice == 1) displayMedicines();
			else if (staffChoice == 2) searchMedicine();
			else if (staffChoice == 3) addMedicine();
			else if (staffChoice == 4) updateMedicine();
			else if (staffChoice == 5) renewStock();
			else if (staffChoice == 6) makeBill();

        } while (staffChoice != 7);
    }
}

        // ===== 4. CUSTOMER =====
		else if (mainChoice == 4) {
    	int custChoice;
    	do
		{
        	cout << "\n--- Customer ---\n";
        	cout << "1. Medicine Search Karo\n";
        	cout << "2. Sari Branches Dekho\n";
        	cout << "3. Customer Support Call\n";
        	cout << "4. Wapis Jao\n";
        	cout << "Choice: ";
        	cin >> custChoice;
        	cin.ignore();
        	if (custChoice == 1) customerSearch();
        	else if (custChoice == 2) displayBranches();
        	else if (custChoice == 3) customerSupport();
    	
		} while (custChoice != 4);
	}
    } while (mainChoice != 5);

    cout << "Thank you for visiting our online pharmacies\n";
    cout << "Allah Hafiz!";
    return 0;
}