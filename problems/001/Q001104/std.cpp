#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    cin >> n;
    long long k = sqrt((double)n);
    while ((k - 1) * k >= n)
        --k;
    while (k * (k + 1) < n)
        ++k;
    cout << k << ' ' << k * (k + 1) - n;
}
