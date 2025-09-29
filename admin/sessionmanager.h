#ifndef SESSIONMANAGER_H
#define SESSIONMANAGER_H

#include <QString>

class SessionManager
{
public:
    static SessionManager& instance()
    {
        static SessionManager _instance;
        return _instance;
    }

    void login(const QString &id, int roleLevel)
    {
        m_loggedIn = true;
        m_userId = id;
        m_roleLevel = roleLevel;
    }

    void logout()
    {
        m_loggedIn = false;
        m_userId.clear();
        m_roleLevel = 0;
    }

    bool isLoggedIn() const { return m_loggedIn; }
    QString userId() const { return m_userId; }
    int roleLevel() const { return m_roleLevel; }

private:
    SessionManager() = default;
    ~SessionManager() = default;

    // 복사 방지
    SessionManager(const SessionManager&) = delete;
    SessionManager& operator=(const SessionManager&) = delete;

    bool m_loggedIn = false;
    QString m_userId;
    int m_roleLevel = 0;
};

#endif // SESSIONMANAGER_H
