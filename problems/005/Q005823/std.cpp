#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long k;
    int d;
    cin >> k >> d;
    string s;
    while (k)
    {
        if (!d)
            --k;
        int x = k % 9;
        if (x >= d)
            ++x;
        s += char('0' + x);
        k /= 9;
    }
    reverse(s.begin(), s.end());
    cout << s;
}
