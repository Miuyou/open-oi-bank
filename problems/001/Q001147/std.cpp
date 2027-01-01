#include <bits/stdc++.h>
using namespace std;
int main()
{
    int x, n = 0;
    long long sum = 0;
    while (cin >> x && x != -1)
    {
        ++n;
        sum += x;
    }
    cout << n << ' ' << sum;
}
