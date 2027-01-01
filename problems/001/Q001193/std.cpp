#include <bits/stdc++.h>
using namespace std;
struct Box
{
    char label;
    int day, temp;
} a[100005];

int main()
{
    int n, k, t;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].label >> a[i].day >> a[i].temp;
    cin >> k >> t;
    a[k].temp = t;
    for (int i = 1; i <= n; ++i)
    {
        cout << a[i].label << ' ' << a[i].day << ' ' << a[i].temp << '\n';
    }
}
