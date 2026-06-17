#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>

using namespace std;

long long comparisons = 0;
long long swapsCount = 0;

class SystemStringToolkit
{
public:
    static bool compareStringIgnoreCase(const string &str1, const string &str2)
    {
        if (str1.length() != str2.length())
        {
            return false;
        }
        for (size_t i = 0; i < str1.length(); i++)
        {
            char c1 = (str1[i] >= 'A' && str1[i] <= 'Z') ? (str1[i] + 32) : str1[i];
            char c2 = (str2[i] >= 'A' && str2[i] <= 'Z') ? (str2[i] + 32) : str2[i];
            if (c1 != c2)
            {
                return false;
            }
        }
        return true;
    }

    static bool validateEmailFormat(const string &email)
    {
        size_t atPos = string::npos;
        size_t dotPos = string::npos;
        for (size_t i = 0; i < email.length(); i++)
        {
            if (email[i] == '@')
            {
                atPos = i;
            }
            else if (email[i] == '.' && atPos != string::npos)
            {
                dotPos = i;
            }
        }
        return (atPos != string::npos && dotPos != string::npos && dotPos > atPos + 1);
    }

    static string integerToString(int value)
    {
        if (value == 0)
        {
            return "0";
        }
        string result = "";
        bool isNegative = false;
        if (value < 0)
        {
            isNegative = true;
            value = -value;
        }
        while (value > 0)
        {
            char digit = '0' + (value % 10);
            result = digit + result;
            value /= 10;
        }
        return isNegative ? ("-" + result) : result;
    }

    static string doubleToString(double value)
    {
        int integerPart = (int)value;
        double fractionalPart = value - integerPart;
        string res = integerToString(integerPart) + ".";
        fractionalPart = round(fractionalPart * 100); // 2 decimal places
        int fracInt = (int)fractionalPart;
        if (fracInt < 10)
        {
            res += "0";
        }
        res += integerToString(fracInt);
        return res;
    }
};

struct Room
{
    int roomId;
    string roomName;
    double roomPrice;
    bool roomAvailable;
    string bedType;
    int floorNumber;
    string wifiPassword;
};

struct Booking
{
    int bookingId;
    int customerId;
    string customerName;
    int roomId;
    string roomType;
    int checkInDay;
    int checkInMonth;
    int checkOutDay;
    int checkOutMonth;
    int checkInYear;
    int checkOutYear;
    int totalGuests;
    double totalPrice;
    string specialRequests;
    bool paymentStatus;
    string bookingTimestamp;
};

struct BookingNode
{
    Booking booking;
    BookingNode *next;
    BookingNode *prev;
};

class Customer;
class Staff;
class BookingLinkedList;
class BookingRecord;

class User
{
protected:
    int userId;
    string emailAddress;
    string password;
    string accessLevel;
    string lastLoginTime;
    bool isActiveSession;

public:
    User()
    {
        userId = 0;
        emailAddress = "";
        password = "";
        accessLevel = "Guest";
        lastLoginTime = "Not_Recorded";
        isActiveSession = false;
    }

    virtual ~User() {};
    virtual void login() = 0;
    virtual void logout() = 0;
    virtual void displayProfile() const = 0;

    void setUserId(int id)
    {
        this->userId = id;
    }
    int getUserId()
    {
        return this->userId;
    }

    void setEmailAddress(string e)
    {
        this->emailAddress = e;
    }
    string getEmailAddress()
    {
        return this->emailAddress;
    }

    void setPassword(string p)
    {
        this->password = p;
    }
    string getPassword()
    {
        return this->password;
    }

    void setAccessLevel(string level)
    {
        this->accessLevel = level;
    }
    string getAccessLevel()
    {
        return this->accessLevel;
    }
};

class Record
{
protected:
    int recordId;
    string creationTimestamp;
    string modifiedTimestamp;
    int operatorId;

public:
    Record()
    {
        recordId = 0;
        creationTimestamp = "YYYY-MM-DD --:--:--";
        modifiedTimestamp = "YYYY-MM-DD --:--:--";
        operatorId = 0;
    }
    virtual ~Record() {};

    virtual void displayRecordDetails() = 0;
    virtual void updateRecordTimestamp(string ts) = 0;

    int getRecordId() const
    {
        recordId;
    }
    void setRecordId(int id)
    {
        recordId = id;
    }
};

class Customer : public User
{
private:
    string name;
    string contactNumber;
    // string passportOrId;
    double loyaltyPoints;
    string membershipStatus;
    string emergencyContact;

public:
    Customer() : User()
    {
        name = "";
        contactNumber = "";
        // passportOrId = "";
        loyaltyPoints = 0.0;
        membershipStatus = "Silver";
        emergencyContact = "";
        this->accessLevel = "Customer";
    }

    ~Customer() override {}

    void login() override
    {
        this->isActiveSession = true;
        this->lastLoginTime = "2026-06-17 15:00:00";
        cout << "\n======================================================================\n";
        cout << " [AUTHENTICATION SUCCESS] Customer Session Established.\n";
        cout << " Welcome back, " << this->name << " [" << this->emailAddress << "]\n";
        cout << " Membership Tier: " << this->membershipStatus << " | Reward Points: " << this->loyaltyPoints << "\n";
        cout << "======================================================================\n";
    }

    void logout() override
    {
        this->isActiveSession = false;
        cout << "\nGuest Profile logged out safely." << endl;
    }

    void displayProfile() const override
    {
        cout << "\n--- CUSTOMER ACCOUNT SPECIFICATIONS ---\n";
        cout << " ID Reference   : " << this->userId << endl;
        cout << " Full Name      : " << this->name << endl;
        cout << " Email Contact  : " << this->emailAddress << endl;
        cout << " Mobile Phone   : " << this->contactNumber << endl;
        // cout << " Government ID  : " << this->passportOrId << "\n";
        cout << " Tier Ranking   : " << this->membershipStatus << endl;
        cout << " Reward Tracker : " << this->loyaltyPoints << " pts\n";
        cout << "----------------------------------------\n";
    }
    void setCustomerDetails(int id, string e, string p, string n, string c, string pid, string mem, double pts)
    {
        // Adding validation logic (Manual implementation)
        if (id <= 0)
            cout << "Error: ID must be a positive integer." << endl;
        if (e.find('@') == string::npos)
        {
            cout << "Error: Invalid email format." << endl;
        }

        this->userId = id;
        this->emailAddress = e;
        this->password = p;
        this->name = n;
        this->contactNumber = c;
        // this->passportOrId = pid;
        this->membershipStatus = mem;
        this->loyaltyPoints = (pts < 0) ? 0 : pts; // Ensure points are non-negative
    }

    string getCustomerName() const
    {
        return this->name;
    }
    string getContactNumber() const
    {
        return this->contactNumber;
    }
    /*string getPassportId() const
    {
        return this->passportOrId;
    }*/
    double getPoints() const
    {
        return this->loyaltyPoints;
    }
    string getTier() const
    {
        return this->membershipStatus;
    }
    void addPoints(double amt)
    {
        // Add defensive programming to handle invalid point inputs
        if (amt < 0)
        {
            cout << "[SYSTEM ERROR] Cannot add negative loyalty points." << endl;
        }

        this->loyaltyPoints += amt;

        // Nested validation logic to ensure tier consistency
        if (this->loyaltyPoints >= 15000 && this->membershipStatus != "PLATINUM")
        {
            this->membershipStatus = "PLATINUM";
            cout << "\n[CONGRATULATIONS] Tier Upgraded to PLATINUM Status!\n";
        }
        else if (this->loyaltyPoints >= 5000 && this->membershipStatus == "SILVER")
        {
            this->membershipStatus = "GOLD";
            cout << "\n[CONGRATULATIONS] Tier Upgraded to GOLD Status!\n";
        }

        cout << "[SYSTEM LOG] Loyalty update processed. Current Balance: " << this->loyaltyPoints << endl;
    }

    friend void saveCustomerToFile(const Customer &c);
    friend bool validateCustomerLogin(string inputEmail, string inputPassword, Customer &loggedInCust);
    friend void modifyCustomerRecordInDatabase(Customer &c);
};

class Staff : public User
{
private:
    string staffRole;
    double salary;
    string department;
    double baselineSalary;
    int clearingAuthorizationCode;
    string shiftRotationAssignment;

public:
    Staff() : User()
    {
        staffRole = "Desk Clerk";
        department = "Front Office Operations";
        baselineSalary = 3500.00;
        clearingAuthorizationCode = 2610;
        shiftRotationAssignment = "Day Shift";
        this->accessLevel = "Staff";
    }

    ~Staff() override {};
    void login() override
    {
        this->isActiveSession = true;
        this->lastLoginTime = "2026-06-17 15:00:00";
        cout << "\n======================================================================\n";
        cout << " [ADMIN AUTHORIZATION SECURED] Administrative Workspace Active." << endl;
        cout << " Operator Account: " << this->emailAddress << " | Clearance Level: " << this->staffRole << endl;
        cout << " Core Department  : " << this->department << " | Assignment: " << this->shiftRotationAssignment << endl;
        cout << "======================================================================\n";
    }

    void logout() override
    {
        this->isActiveSession = false;
        cout << "\n[Security Alert] Administrative interface closed down. Terminal locked.\n";
    }

    void displayProfile() const override
    {
        cout << "\n--- INTERNAL STAFF AUTHORIZATION TRACKING ---\n";
        cout << " Employee ID    : " << this->userId << endl;
        cout << " Control Email  : " << this->emailAddress << endl;
        cout << " Assigned Role  : " << this->staffRole << endl;
        cout << " Division Sector: " << this->department << endl;
        cout << " Assigned Shift : " << this->shiftRotationAssignment << endl;
        cout << "----------------------------------------------\n";
    }
    void configureStaffAsset(int id, string e, string p, string role, string dept, double sal, int auth)
    {

        this->userId = id;
        this->emailAddress = e;
        this->password = p;
        this->staffRole = role;
        this->department = dept;
        this->baselineSalary = sal;
        this->clearingAuthorizationCode = auth;
    }

    int getAuthCode() const
    {
        return this->clearingAuthorizationCode;
    }
    string getRole() const
    {
        return this->staffRole;
    }

    friend void generateSystemDiagnosticsLog(const Staff &s, BookingLinkedList &databaseRef);
};
class BookingRecord : public Record
{
private:
    int linkageCustomerId;
    int linkageRoomId;
    double allocatedPriceCheckpoint;
    string auditStatusSignature;

public:
    BookingRecord() : Record()
    {
        linkageCustomerId = 0;
        linkageRoomId = 0;
        allocatedPriceCheckpoint = 0.0;
        auditStatusSignature = "UNAUDITED";
    }

    ~BookingRecord() override {}

    void displayRecordDetails() override
    {
        cout << " [LOG] Record ID: " << this->recordId
             << " | Assumed Guest Ref: " << this->linkageCustomerId
             << " | Targeted Key Unit: " << this->linkageRoomId
             << " | Total Computed Revenue Locked: RM " << this->allocatedPriceCheckpoint
             << " | Security Audit Tag: " << this->auditStatusSignature << "\n";
    }

    void updateRecordTimestamp(string ts) override
    {
        this->modifiedTimestamp = ts;
        this->auditStatusSignature = "AUDIT_COMPLETED_PASSED";
    }

    void compileRecordTrackingMatrix(int recId, int custId, int rmId, double totalCash, int opId)
    {
        if (recId <= 0 || custId <= 0 || rmId <= 0)
        {
            cout << "[ERROR] Invalid ID provided for record matrix." << endl;
        }
        if (totalCash < 0.0)
        {
            cout << "[ERROR] Revenue cannot be negative." << endl;
        }

        this->recordId = recId;
        this->linkageCustomerId = custId;
        this->linkageRoomId = rmId;
        this->allocatedPriceCheckpoint = totalCash;
        this->operatorId = opId;

        // Mark as initialized
        this->auditStatusSignature = "INITIALIZED_PENDING_AUDIT";
    }
};

class BookingLinkedList
{
private:
    BookingNode *head;
    BookingNode *tail;
    int nodeSequenceCounter;

public:
    BookingLinkedList()
    {
        head = NULL;
        tail = NULL;
        nodeSequenceCounter = 0;
    }

    ~BookingLinkedList()
    {
        clearEntireList();
    }

    void clearEntireList()
    {
        BookingNode *iteratorElement = head;
        while (iteratorElement != NULL)
        {
            BookingNode *nodeToDispose = iteratorElement;
            iteratorElement = iteratorElement->next;
            delete nodeToDispose;
        }
        head = NULL;
        tail = NULL;
        nodeSequenceCounter = 0;
    }

    int getCount() const
    {
        return nodeSequenceCounter;
    }

    bool isEmpty() const
    {
        return head == NULL;
    }

    void insertBack(Booking dataUnit)
    {
        BookingNode *newNode = new BookingNode();
        newNode->booking = dataUnit;
        newNode->next = NULL;
        newNode->prev = NULL;

        if (head == NULL)
        {
            head = newNode;
            tail = newNode;
        }
        else
        {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        nodeSequenceCounter++;
    }

    void insertFront(Booking dataUnit)
    {
        BookingNode *newNode = new BookingNode();
        newNode->booking = dataUnit;
        newNode->next = NULL;
        newNode->prev = NULL;

        if (head == NULL)
        {
            head = newNode;
            tail = newNode;
        }
        else
        {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        nodeSequenceCounter++;
    }

    bool deleteBookingNode(int referenceBookingId)
    {
        if (head == NULL)
            return false;
        BookingNode *targetIterator = head;
        while (targetIterator != NULL)
        {
            if (targetIterator->booking.bookingId == referenceBookingId)
            {
                if (targetIterator == head)
                {
                    head = head->next;
                    if (head != NULL)
                        head->prev = NULL;
                    else
                        tail = NULL;
                }
                else if (targetIterator == tail)
                {
                    tail = tail->prev;
                    if (tail != NULL)
                        tail->next = NULL;
                    else
                        head = NULL;
                }
                else
                {
                    targetIterator->prev->next = targetIterator->next;
                    targetIterator->next->prev = targetIterator->prev;
                }
                delete targetIterator;
                nodeSequenceCounter--;
                return true;
            }
            targetIterator = targetIterator->next;
        }
        return false;
    }

    void displayAll() const
    {
        if (head == NULL)
        {
            cout << "\n [Notice] The runtime memory registers contain zero active hotel reservations.\n";
            return;
        }
        cout << "\n";
        cout << string(130, '=') << "\n";
        cout << "ID";
        cout << "\tCust-ID";
        cout << "\tGuest Name";
        cout << "\tRoom-ID";
        cout << "\tRoom Category";
        cout << "\tCheck-In Date";
        cout << "\tCheck-Out Date";
        cout << "\tGuests";
        cout << "\tRevenue Lock";
        cout << "\tStatus\n";
        cout << string(130, '-') << "\n";
        BookingNode *tracePointer = head;
        while (tracePointer != NULL)
        {
            cout << tracePointer->booking.bookingId << "\t"
                 << tracePointer->booking.customerId << "\t"
                 << tracePointer->booking.customerName << "\t\t"
                 << tracePointer->booking.roomId << "\t"
                 << tracePointer->booking.roomType << "\t"
                 << tracePointer->booking.checkInDay << "/" << tracePointer->booking.checkInMonth << "/" << tracePointer->booking.checkInYear << "\t"
                 << tracePointer->booking.checkOutDay << "/" << tracePointer->booking.checkOutMonth << "/" << tracePointer->booking.checkOutYear << "\t"
                 << tracePointer->booking.totalGuests << "\tRM "
                 << tracePointer->booking.totalPrice << "\t"
                 << (tracePointer->booking.paymentStatus ? "CONFIRMED" : "PENDING") << "\n";
            tracePointer = tracePointer->next;
        }
        cout << string(130, '=') << "\n";
    }

    Booking *mapToContiguousMemoryBuffer()
    {
        if (nodeSequenceCounter == 0)
        {
            return NULL;
        }
        Booking *buffer = new Booking[nodeSequenceCounter];
        BookingNode *dynamicScout = head;
        for (int i = 0; i < nodeSequenceCounter; i++)
        {
            buffer[i] = dynamicScout->booking;
            dynamicScout = dynamicScout->next;
        }
        return buffer;
    }

    void overlayListStructuresFromArray(Booking *contiguousBuffer)
    {
        if (contiguousBuffer == NULL || head == NULL)
        {
            return;
        }
        BookingNode *trackingTarget = head;
        for (int i = 0; i < nodeSequenceCounter; i++)
        {
            trackingTarget->booking = contiguousBuffer[i];
            trackingTarget = trackingTarget->next;
        }
    }

    void sortBookingsByIdPolymorphicHeap();
    void sortBookingsByPricePolymorphicShell();
    void runTraceHeapSortInteractive();
    void runTraceShellSortInteractive();
    BookingNode *searchBinaryTreeMirrorEngine(int searchingId);

    friend void backupLinkedListToTxt(BookingLinkedList &list);
};