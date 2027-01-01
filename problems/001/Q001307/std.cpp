#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n[4], b;
    long long old = 1, total = 1;
    for (int i = 0; i < 4; ++i)
    {
        cin >> n[i];
        old *= n[i];
    }
    for (int i = 0; i < 4; ++i)
    {
        int h;
        cin >> h;
        total *= n[i] + 2 * h;
    }
    cin >> b;
    cout << total << ' ' << total - old << ' ' << total * b;
}
