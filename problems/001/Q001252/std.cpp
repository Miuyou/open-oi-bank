#include <bits/stdc++.h>
using namespace std;
int main()
{
    int k;
    string s;
    cin >> k >> s;
    int n = s.size(), need = 0;
    for (int i = 0; i < n / 2; ++i)
        need += s[i] != s[n - 1 - i];
    if (need > k)
    {
        cout << -1;
        return 0;
    }
    for (int i = 0; i < n / 2; ++i)
    {
        int j = n - 1 - i;
        int diff = s[i] != s[j];
        need -= diff;
        int cost = (s[i] != 'a') + (s[j] != 'a');
        if (k - cost >= need)
        {
            s[i] = s[j] = 'a';
            k -= cost;
        }
        else
        {
            s[i] = s[j] = min(s[i], s[j]);
            k -= diff;
        }
    }
    if (n % 2 && k)
        s[n / 2] = 'a';
    cout << s;
}
