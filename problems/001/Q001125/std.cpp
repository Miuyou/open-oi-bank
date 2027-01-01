#include <bits/stdc++.h>
using namespace std;
int main()
{
    int k;
    long long x;
    cin >> k >> x;
    switch (k)
    {
    case 1:
        x *= 3;
        [[fallthrough]];
    case 2:
        x = (x + 1) / 2;
        [[fallthrough]];
    case 3:
        x = 2 * x + 1;
    }
    cout << x;
}
