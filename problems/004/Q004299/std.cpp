#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    long long s = 0;
    while (n--)
    {
        long long x;
        cin >> x;
        s ^= x;
    }
    cout << (s ? "First" : "Second");
}
