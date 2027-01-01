#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    char mode;
    cin >> n >> mode;
    vector<long long> a(n);
    for (auto &x : a)
        cin >> x;
    if (mode == 'V')
    {
        int i = 0;
        for (auto x : a)
        {
            int p, d;
            cin >> p >> d;
            a[p - 1] += d;
            if (i++)
                cout << ' ';
            cout << x;
        }
    }
    else
    {
        int i = 0;
        for (const auto &x : a)
        {
            int p, d;
            cin >> p >> d;
            a[p - 1] += d;
            if (i++)
                cout << ' ';
            cout << x;
        }
    }
}
