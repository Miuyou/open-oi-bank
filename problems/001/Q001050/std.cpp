#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long e;
    int n;
    cin >> e >> n;
    while (n--)
    {
        long long l, r;
        cin >> l >> r;
        if (l < e)
            e += r - l;
    }
    cout << e;
}
