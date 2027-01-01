#include <bits/stdc++.h>
using namespace std;
long long a[200010];
int main()
{
    int n, big = 0, one = 0;
    long long s = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        big += a[i] > 1;
        one += a[i] == 1;
        s ^= a[i];
    }
    if (!big)
    {
        if (one % 2)
            cout << "Second 0";
        else
            cout << "First " << one;
    }
    else if (big == 1)
        cout << "First 1";
    else
    {
        int cnt = 0;
        for (int i = 1; i <= n; ++i)
            cnt += (a[i] ^ s) < a[i];
        cout << (cnt ? "First " : "Second ") << cnt;
    }
}
