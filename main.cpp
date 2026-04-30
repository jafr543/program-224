#include <iostream>
#include <string>
#include <ctime>

using namespace std;

short EnterNumber(string massage)
{
short Number;
cout << massage;
cin >> Number;
return Number;
}

bool IsLeapyear(short Year)
{
    return(Year%400==0) || (Year%4==0 && Year%100!=0);
}

short daysinMonth(short month,short year)
{
    if(month<1 || month>12)
    return 0;

    short arr31[12]={31,28,31,30,31,30,31,31,30,31,30,31};

    return (month==2)? (IsLeapyear(year)? 29 : 28) : (month=arr31[month-1]);
}

struct stDate
{
    short Year;
    short Month;
    short Day;

};

struct stPeriods
{
    stDate DateSt;
    stDate DateEn;
};

bool LastDayinMonth(stDate Date1)
{
    return (Date1.Day>=daysinMonth(Date1.Month,Date1.Year));
}

bool LastMonthinyear (stDate Date1)
{
    return (Date1.Month==12);
}

stDate increaseTheDateoneDay(stDate Date)
{
    if(LastDayinMonth(Date))
    {
       if(LastMonthinyear(Date))
       {
         Date.Day=1;
         Date.Month=1;
         Date.Year++;
       }
       else
       {
           Date.Day=1;
           Date.Month++;
       }
    }
    else
    {
        Date.Day++;
    }

    return  Date;
}

bool IsDate1BeforeDate2(stDate Date1, stDate Date2)
{
return (Date1.Year < Date2.Year) ? true :

((Date1.Year ==Date2.Year) ? (Date1.Month < Date2.Month ? true :

(Date1.Month ==Date2.Month ? Date1.Day < Date2.Day : false)) : false);

}

bool IsDate1EqualDate2(stDate Date1, stDate Date2)
{
return (Date1.Year == Date2.Year) ? ((Date1.Month ==
Date2.Month) ? ((Date1.Day == Date2.Day) ? true : false) : false)
: false;
}

bool IsDate1AfterDate2(stDate Date1,stDate Date2)
{
    return (!IsDate1BeforeDate2(Date1,Date2) && !IsDate1EqualDate2(Date1,Date2));
}

enum enCompareDates{
    Befor=-1,Equal=0,After=1
    };

enCompareDates CompareDate(stDate Date1,stDate Date2)
{
    if(IsDate1BeforeDate2(Date1,Date2))
    {
        return enCompareDates::Befor;
    }

    if(IsDate1EqualDate2(Date1,Date2))
    {
        return enCompareDates::Equal;
    }

    return enCompareDates::After;
}

int GetDifferenceInDays(stDate Date1, stDate Date2, bool IncludeEndDay = false)
{
int Days = 0;
while (IsDate1BeforeDate2(Date1, Date2))
{
Days++;

Date1 = increaseTheDateoneDay(Date1);
}
return IncludeEndDay ? ++Days : Days;
}

bool isValidate(stDate Date)
{
    return (Date.Day>daysinMonth(Date.Month,Date.Year))? false : (Date.Month>12||Date.Month<1)? false :

    (Date.Year<=0)? false : true;
}

stDate FullDate()
{
 stDate Date;

Date.Day=EnterNumber("\nEnter Number of Day: ");

Date.Month=EnterNumber("\nEnter Number of Month: ");

Date.Year=EnterNumber("\nEnter Number of Year: ");

 return Date;
}

stPeriods FullPeriods()
{
    stPeriods PeriodsDate;

    cout << "\nEnter start Date: \n";

    PeriodsDate.DateSt=FullDate();
    cout << "\n==========================\n";
    cout << "Enter End Date: \n";
    PeriodsDate.DateEn=FullDate();
    cout << "\n===========================\n";
    return PeriodsDate;
}

stDate GetSystemDate()
{
stDate Date;
time_t t = time(0);
tm* now = localtime(&t);
Date.Year = now->tm_year + 1900;
Date.Month = now->tm_mon + 1;
Date.Day = now->tm_mday;
return Date;
}

int main()
{
    cout << "\nPleas Enter Date:\n";
    stDate Date = FullDate();

        if(isValidate(Date))
        {
            cout << "  \n\nYes: Date Is Valid\n";
        }
        else
        {
            cout << "  \n\nNo: Date Is Not Valid \n";
        }

system("pause>0");

}
