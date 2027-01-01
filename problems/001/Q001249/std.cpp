#include <bits/stdc++.h>
using namespace std;
int cnt[26], a[26];
int main()
{
    string s;
    cin >> s;
    for (char c : s)
        cnt[c - 'a']++;
    int m = 0;
    for (int i = 0; i < 26; ++i)
        if (cnt[i] % 2)
            a[m++] = i;
    for (int i = 0; i < m / 2; ++i)
    {
        cnt[a[i]]++;
        cnt[a[m - 1 - i]]--;
    }
    cout << m / 2 << "\n";
    for (int i = 0; i < 26; ++i)
        cout << string(cnt[i] / 2, 'a' + i);
    if (m % 2)
        cout << char('a' + a[m / 2]);
    for (int i = 25; i >= 0; --i)
        cout << string(cnt[i] / 2, 'a' + i);
}
