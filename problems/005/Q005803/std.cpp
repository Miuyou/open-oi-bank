#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long t = 0;
    cin >> n;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        t = (t / x + 1) * x;
    }
    cout << t;
}
