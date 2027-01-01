#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, first = 0;
    long long k, p = 1;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        if (!x)
            p = 0;
        else if (p > k / x)
            p = k + 1;
        else
            p *= x;
        if (!first && p > k)
            first = i;
    }
    cout << first << ' ';
    if (p > k)
        cout << "BIG";
    else
        cout << p;
}
