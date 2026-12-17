

#include "transactionLine.cpp"
#include "LinkedList.cpp"


using namespace std;
class Transaction
{
private:

    int transactionNumber;
    int customerID;
    int counterID;
    int finishTime;

    LinkedList<TransactionLine> acceptedLines;
    double billTotal;

public:

    Transaction()
    {
        transactionNumber = 0;
        customerID = 0;
        counterID = 0;
        finishTime = 0;
        billTotal = 0;
    }

    Transaction(int transNum, int custID, int countID, int time)
    {
        transactionNumber = transNum;
        customerID = custID;
        counterID = countID;
        finishTime = time;
        billTotal = 0;
    }

    void addLine(TransactionLine line)
    {
        acceptedLines.insertLast(line);
        billTotal += line.getSubtotal();
    }

    int getTransactionNumber()
    {
        return transactionNumber;
    }

    int getCustomerID()
    {
        return customerID;
    }

    int getCounterID()
    {
        return counterID;
    }

    int getFinishTime()
    {
        return finishTime;
    }

    double getBillTotal()
    {
        return billTotal;
    }

    LinkedList<TransactionLine>& getAcceptedLines()
{
    return acceptedLines;
}

};
