#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long a = 0, b = 0, c = 0;
    cin >> n;
    while (n--)
    {
        string s;
        cin >> s;
        a += s[0] == '1';
        b += s[1] == '1';
        c += s == "11";
    }
    cout << a * b - c;
}
