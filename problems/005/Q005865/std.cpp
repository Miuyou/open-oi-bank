#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    cin >> n;
    int i = 1;
    while (n % i == 0)
        ++i;
    cout << i - 1;
}
