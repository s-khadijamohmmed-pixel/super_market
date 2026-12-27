
#ifndef TRANSACTION_H
#define TRANSACTION_H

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

    // BONUS CHANGE:
    // Stores whether this transaction has been undone.
    bool undone;

public:

    Transaction()
    {
        transactionNumber = 0;
        customerID = 0;
        counterID = 0;
        finishTime = 0;
        billTotal = 0;
        undone = false;
    }

    Transaction(int transNum, int custID, int countID, int time)
    {
        transactionNumber = transNum;
        customerID = custID;
        counterID = countID;
        finishTime = time;
        billTotal = 0;
        undone = false;
    }

    void addLine(TransactionLine line)
    {
        acceptedLines.insertLast(line);
        billTotal += line.getSubtotal();
    }

    int getTransactionNumber() const
    {
        return transactionNumber;
    }

    int getCustomerID() const
    {
        return customerID;
    }

    int getCounterID() const
    {
        return counterID;
    }

    int getFinishTime() const
    {
        return finishTime;
    }

    double getBillTotal() const
    {
        return billTotal;
    }

    LinkedList<TransactionLine>& getAcceptedLines()
    {
        return acceptedLines;
    }

    // BONUS CHANGE:
    // Returns whether this transaction has been undone.
    bool isUndone() const
    {
        return undone;
    }

    // BONUS CHANGE:
    // Marks the transaction as undone without deleting its data.
    void setUndone()
    {
        undone = true;
    }
};

#endif