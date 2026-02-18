#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm> // For search helper

using namespace std;

struct IVD_Audit_Entry {
    int id;
    string businessName;
    string contactPerson;
    string contactTitle;
    string contactPhone;

    double totalFunding;
    double personnelSpend;
    double dataProcessing;
    double paternityTesting;
    double centralServices;
    double otherDirect;

    double unallocatedFunds;
    string riskStatus;
};

class ForensicSystem {
private:
    vector<IVD_Audit_Entry> records;
    int nextId = 1;

    string calculateRisk(double total, double spent, double salaries) {
        double gap = total - spent;
        if (gap > (total * 0.10) || (salaries / total) > 0.70) return "HIGH RISK / AUDIT";
        if (gap > (total * 0.05) || gap < 0) return "MEDIUM RISK / REVIEW";
        return "LOW RISK / COMPLIANT";
    }

    // Helper to make search case-insensitive
    string toLower(string data) {
        transform(data.begin(), data.end(), data.begin(), ::tolower);
        return data;
    }

public:
    void addNewAudit() {
        IVD_Audit_Entry entry;
        entry.id = nextId++;

        cout << "\n==========================================" << endl;
        cout << "   STEP 1: BUSINESS & CONTACT IDENTITY" << endl;
        cout << "==========================================" << endl;
        cout << "Business/Agency Name: "; cin.ignore(); getline(cin, entry.businessName);
        cout << "Contact Person Name: "; getline(cin, entry.contactPerson);
        cout << "Contact Job Title:   "; getline(cin, entry.contactTitle);
        cout << "Contact Phone/Email: "; getline(cin, entry.contactPhone);

        cout << "\n==========================================" << endl;
        cout << "   STEP 2: FINANCIAL DATA ENTRY" << endl;
        cout << "==========================================" << endl;
        cout << "Total IV-D Funding Received ($): "; cin >> entry.totalFunding;
        cout << "Spending - Personnel (Salaries): "; cin >> entry.personnelSpend;
        cout << "Spending - Data Processing (IT): "; cin >> entry.dataProcessing;
        cout << "Spending - Paternity Lab Fees:   "; cin >> entry.paternityTesting;
        cout << "Spending - Central Services (Rent, ETC):     "; cin >> entry.centralServices;
        cout << "Spending - Other Direct Costs:   "; cin >> entry.otherDirect;

        double totalSpent = entry.personnelSpend + entry.dataProcessing +
            entry.paternityTesting + entry.centralServices +
            entry.otherDirect;

        entry.unallocatedFunds = entry.totalFunding - totalSpent;
        entry.riskStatus = calculateRisk(entry.totalFunding, totalSpent, entry.personnelSpend);

        records.push_back(entry);
        cout << "\n[!] Audit Entry Logged for " << entry.businessName << endl;
        cout << "[!] Status: " << entry.riskStatus << endl;
    }

    void searchByBusiness() {
        if (records.empty()) { cout << "\nNo records to search." << endl; return; }

        string query;
        cout << "\nEnter Business Name to Search: ";
        cin.ignore();
        getline(cin, query);
        query = toLower(query);

        bool found = false;
        for (const auto& r : records) {
            if (toLower(r.businessName).find(query) != string::npos) {
                cout << "\n--- MATCH FOUND ---" << endl;
                cout << "Agency:  " << r.businessName << endl;
                cout << "Contact: " << r.contactPerson << endl;
                cout << "Title:   " << r.contactTitle << endl;
                cout << "Phone:   " << r.contactPhone << endl;
                cout << "Risk:    " << r.riskStatus << endl;
                cout << "-------------------" << endl;
                found = true;
            }
        }
        if (!found) cout << "\nNo business found with that name." << endl;
    }

    void displayFullGrid() {
        if (records.empty()) { cout << "\nNo records found." << endl; return; }

        cout << "\n" << setfill('=') << setw(130) << "=" << endl;
        cout << setfill(' ') << left << setw(5) << "ID"
            << setw(20) << "Agency"
            << setw(20) << "Contact"
            << setw(15) << "Funding"
            << setw(15) << "Salaries"
            << setw(15) << "Gap"
            << "Risk Assessment" << endl;
        cout << setfill('-') << setw(130) << "-" << setfill(' ') << endl;

        for (const auto& r : records) {
            cout << left << setw(5) << r.id
                << setw(20) << r.businessName
                << setw(20) << r.contactPerson
                << "$" << setw(14) << fixed << setprecision(2) << r.totalFunding
                << "$" << setw(14) << r.personnelSpend
                << "$" << setw(14) << r.unallocatedFunds
                << r.riskStatus << endl;
        }
        cout << setfill('=') << setw(130) << "=" << endl;
    }

    void exportReport(string filename) {
        ofstream file(filename);
        file << "ID,Agency,Contact,Title,Phone,TotalFunding,Salaries,DataProcessing,Paternity,Rent,Other,Gap,Risk\n";
        for (const auto& r : records) {
            file << r.id << "," << r.businessName << "," << r.contactPerson << "," << r.contactTitle << ","
                << r.contactPhone << "," << r.totalFunding << "," << r.personnelSpend << ","
                << r.dataProcessing << "," << r.paternityTesting << "," << r.centralServices << ","
                << r.otherDirect << "," << r.unallocatedFunds << "," << r.riskStatus << "\n";
        }
        file.close();
        cout << "\nProfessional report exported to " << filename << endl;
    }
};

int main() {
    ForensicSystem sys;
    int choice;
    do {
        cout << "\n--- TITLE IV-D PRECISION FORENSIC TRACKER ---";
        cout << "\n1. Start New Audit Entry";
        cout << "\n2. View Full Forensic Ledger";
        cout << "\n3. Search by Business Name";
        cout << "\n4. Export Report to CSV";
        cout << "\n5. Exit";
        cout << "\nSelection: ";
        cin >> choice;

        if (choice == 1) sys.addNewAudit();
        else if (choice == 2) sys.displayFullGrid();
        else if (choice == 3) sys.searchByBusiness();
        else if (choice == 4) sys.exportReport("Full_Audit_Trail.csv");

    } while (choice != 5);
    return 0;
}