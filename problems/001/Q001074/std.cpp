#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        char a, b, c;
        cin >> a >> b >> c;
        bool low = a == '1' || (b == '1' && c == '0');
        bool high = a != '0' || (b != '0' && c != '1');
        if (low)
            cout << "ON\n";
        else if (!high)
            cout << "OFF\n";
        else
            cout << "MAYBE\n";
    }
}
