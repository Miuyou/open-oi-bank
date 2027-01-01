#include <bits/stdc++.h>
using namespace std;
int high;
void record(int x)
{
    static int low;
    if (x > high)
    {
        int old = high;
        high = x;
        cout << high << " " << low << " " << old << "\n";
    }
    else if (x < low)
    {
        int old = low;
        low = x;
        cout << high << " " << low << " " << old << "\n";
    }
    else
    {
        cout << high << " " << low << " ?\n";
    }
}
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        int x;
        cin >> x;
        record(x);
    }
}
