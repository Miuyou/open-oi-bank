#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    int k;
    cin >> n >> k;
    long long x = n;
    while (__builtin_popcountll(x) > k)
        x += x & -x;
    cout << x - n;
}
