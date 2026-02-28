#include <iostream>
#include <iomanip>

using namespace std;

class Time
{
private:
    int hours;
    int minutes;
    int seconds;

    void Normalize()
    {
        if (seconds >= 60)
        {
            minutes += seconds / 60;
            seconds %= 60;
        }

        if (minutes >= 60)
        {
            hours += minutes / 60;
            minutes %= 60;
        }

        if (seconds < 0 || minutes < 0 || hours < 0)
        {
            hours = minutes = seconds = 0;
        }
    }

    int ToSeconds() const
    {
        return hours * 3600 + minutes * 60 + seconds;
    }

public:
    Time()
    {
        hours = 0;
        minutes = 0;
        seconds = 0;
    }

    Time(int h, int m, int s)
    {
        hours = h;
        minutes = m;
        seconds = s;
        Normalize();
    }

    explicit Time(int totalSeconds)
    {
        hours = totalSeconds / 3600;
        minutes = (totalSeconds / 60) % 60;
        seconds = totalSeconds % 60;
    }

    void Show() const
    {
        cout << setw(2) << setfill('0') << hours << ":"
            << setw(2) << setfill('0') << minutes << ":"
            << setw(2) << setfill('0') << seconds << endl;
    }

    void operator++()
    {
        seconds++;
        Normalize();
    }


    Time operator+(const Time& other) const
    {
        return Time(this->ToSeconds() + other.ToSeconds());
    }

    Time operator-(const Time& other) const
    {
        int result = this->ToSeconds() - other.ToSeconds();
        if (result < 0) result = 0;
        return Time(result);
    }

    Time operator*(const Time& other) const
    {
        return Time(this->ToSeconds() * other.ToSeconds());
    }

    Time operator/(const Time& other) const
    {
        if (other.ToSeconds() == 0)
        {
            return Time();
        }
        return Time(this->ToSeconds() / other.ToSeconds());
    }


    bool operator>(const Time& other) const
    {
        return this->ToSeconds() > other.ToSeconds();
    }

    bool operator<(const Time& other) const
    {
        return this->ToSeconds() < other.ToSeconds();
    }

    bool operator>=(const Time& other) const
    {
        return this->ToSeconds() >= other.ToSeconds();
    }

    bool operator<=(const Time& other) const
    {
        return this->ToSeconds() <= other.ToSeconds();
    }

    bool operator==(const Time& other) const
    {
        return this->ToSeconds() == other.ToSeconds();
    }

    bool operator!=(const Time& other) const
    {
        return this->ToSeconds() != other.ToSeconds();
    }
};

int main()
{
    Time t1(1, 30, 40);
    Time t2(5555);

    t1.Show();
    t2.Show();

    cout << "After ++ : ";
    ++t1;
    t1.Show();

    Time sum = t1 + t2;
    cout << "Sum: ";
    sum.Show();

    if (t1 > t2)
        cout << "t1 > t2\n";
    else
        cout << "t1 <= t2\n";

}