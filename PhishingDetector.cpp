#include "PhishingDetector.h"
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <ctime>
#include <iomanip>

using namespace System;
using namespace System::Net;
using namespace System::Net::Sockets;
using namespace System::IO;
using namespace System::Text;
using namespace System::Security::Cryptography::X509Certificates;

std::string PhishingDetector::CheckPhishing(const std::string& url) {
    std::stringstream result;
    result << "Перевірка URL: " << url << "\n";

    // Перевірка скорочених посилань
    if (IsShortenedUrl(url)) {
        result << "Попередження: Виявлено використання сервісу скорочення посилань.\n";
    }
    else {
        result << "Скорочені посилання не виявлено.\n";
    }

    // Перевірка редиректів
    if (HasRedirect(url)) {
        result << "Попередження: Виявлено перенаправлення (редирект).\n";
    }
    else {
        result << "Перенаправлення не виявлено.\n";
    }

    // Перевірка віку домену
    result << CheckDomainAge(url);

    // Перевірка SSL-сертифіката
    result << CheckSSLCertificate(url);

    // Перевірка репутації домену
    if (IsBlacklisted(url)) {
        result << "Попередження: Домен знаходиться в чорному списку фішингових сайтів.\n";
    }
    else {
        result << "Домен не знайдено в чорному списку.\n";
    }

    // Логування результатів
    std::string resultStr = result.str();
    LogResult(url, resultStr);

    return resultStr + "\n";
}

std::string PhishingDetector::CheckFile(const std::string& filePath) {
    std::stringstream result;
    result << "Перевірка файлу: " << filePath << "\n";

    try {
        // Перевірка розширення файлу
        std::string extension;
        size_t dotPos = filePath.find_last_of('.');
        if (dotPos != std::string::npos) {
            extension = filePath.substr(dotPos);
            std::transform(extension.begin(), extension.end(), extension.begin(), ::tolower);
        }

        std::vector<std::string> suspiciousExtensions = { ".exe", ".bat", ".js", ".vbs", ".scr" };
        if (std::find(suspiciousExtensions.begin(), suspiciousExtensions.end(), extension) != suspiciousExtensions.end()) {
            result << "Попередження: Виявлено підозріле розширення файлу (" << extension << ").\n";
        }
        else {
            result << "Підозріле розширення файлу не виявлено.\n";
        }

        // Читання вмісту файлу
        String^ managedFilePath = gcnew String(filePath.c_str());
        String^ fileContent = File::ReadAllText(managedFilePath);
        std::string content;
        array<Char>^ chars = fileContent->ToCharArray();
        for (int i = 0; i < chars->Length; ++i) {
            content += static_cast<char>(chars[i]);
        }

        // Перевірка на ключові слова фішингу
        std::vector<std::string> phishingKeywords = {
            "http://", "https://", "login", "password", "bank", "credit card"
        };
        bool foundPhishing = false;
        for (const auto& keyword : phishingKeywords) {
            if (content.find(keyword) != std::string::npos) {
                foundPhishing = true;
                break;
            }
        }

        if (foundPhishing) {
            result << "Попередження: Виявлено підозрілий вміст у файлі (можливі фішингові елементи).\n";
        }
        else {
            result << "Підозрілий вміст у файлі не виявлено.\n";
        }
    }
    catch (Exception^ ex) {
        std::string errorMsg;
        array<Char>^ errorChars = ex->Message->ToCharArray();
        for (int i = 0; i < errorChars->Length; ++i) {
            errorMsg += static_cast<char>(errorChars[i]);
        }
        result << "Помилка перевірки файлу: " << errorMsg << "\n";
    }

    std::string resultStr = result.str();
    LogResult(filePath, resultStr);
    return resultStr + "\n";
}

std::string PhishingDetector::CheckEmail(const std::string& emailPath) {
    std::stringstream result;
    result << "Перевірка електронного листа: " << emailPath << "\n";

    try {
        // Читання вмісту листа
        String^ managedEmailPath = gcnew String(emailPath.c_str());
        String^ emailContent = File::ReadAllText(managedEmailPath);
        std::string content;
        array<Char>^ chars = emailContent->ToCharArray();
        for (int i = 0; i < chars->Length; ++i) {
            content += static_cast<char>(chars[i]);
        }

        // Перевірка заголовків
        bool suspiciousSender = false;
        if (content.find("From:") != std::string::npos) {
            size_t fromPos = content.find("From:");
            size_t endLine = content.find("\n", fromPos);
            std::string fromLine = content.substr(fromPos, endLine - fromPos);
            if (fromLine.find("@") == std::string::npos || fromLine.find("paypal-secure-login.com") != std::string::npos) {
                suspiciousSender = true;
            }
        }

        if (suspiciousSender) {
            result << "Попередження: Виявлено підозрілого відправника.\n";
        }
        else {
            result << "Підозрілий відправник не виявлено.\n";
        }

        // Перевірка вмісту на ключові слова фішингу
        std::vector<std::string> phishingKeywords = {
            "your account has been compromised",
            "update your payment information",
            "click here to login",
            "urgent action required"
        };
        bool foundPhishing = false;
        for (const auto& keyword : phishingKeywords) {
            if (content.find(keyword) != std::string::npos) {
                foundPhishing = true;
                break;
            }
        }

        if (foundPhishing) {
            result << "Попередження: Виявлено підозрілий вміст листа (можливі фішингові елементи).\n";
        }
        else {
            result << "Підозрілий вміст листа не виявлено.\n";
        }

        // Перевірка на згадки вкладень
        if (content.find("attachment") != std::string::npos || content.find("Content-Disposition: attachment") != std::string::npos) {
            result << "Попередження: Лист містить згадки про вкладення, перевірте їх окремо.\n";
        }
        else {
            result << "Згадки про вкладення не виявлено.\n";
        }
    }
    catch (Exception^ ex) {
        std::string errorMsg;
        array<Char>^ errorChars = ex->Message->ToCharArray();
        for (int i = 0; i < errorChars->Length; ++i) {
            errorMsg += static_cast<char>(errorChars[i]);
        }
        result << "Помилка перевірки листа: " << errorMsg << "\n";
    }

    std::string resultStr = result.str();
    LogResult(emailPath, resultStr);
    return resultStr + "\n";
}

bool PhishingDetector::IsShortenedUrl(const std::string& url) {
    std::vector<std::string> shorteners = {
        "bit.ly", "tinyurl.com", "t.co", "goo.gl", "ow.ly"
    };
    for (const auto& shortener : shorteners) {
        if (url.find(shortener) != std::string::npos) {
            return true;
        }
    }
    return false;
}

bool PhishingDetector::HasRedirect(const std::string& url) {
    try {
        // Конвертація std::string у System::String
        if (url.length() > static_cast<size_t>(Int32::MaxValue)) {
            return false; // Захист від переповнення
        }
        array<Char>^ chars = gcnew array<Char>(static_cast<int>(url.length()));
        for (size_t i = 0; i < url.length(); ++i) {
            chars[i] = url[i];
        }
        String^ managedUrl = gcnew String(chars);

        // Витягуємо домен із початкового URL
        Uri^ uri = gcnew Uri(managedUrl);
        String^ originalDomain = uri->Host->ToLower();

        // Створення HTTP-запиту через .NET
        HttpWebRequest^ request = (HttpWebRequest^)WebRequest::Create(managedUrl);
        request->AllowAutoRedirect = false;
        request->Method = "HEAD";
        request->Timeout = 5000;

        HttpWebResponse^ response = (HttpWebResponse^)request->GetResponse();
        int statusCode = (int)response->StatusCode;
        bool hasRedirect = (statusCode == 301 || statusCode == 302);

        // Якщо є редирект, перевіряємо, чи веде він до того самого домену
        if (hasRedirect) {
            String^ redirectUrl = response->GetResponseHeader("Location");
            if (!String::IsNullOrEmpty(redirectUrl)) {
                Uri^ redirectUri = gcnew Uri(redirectUrl);
                String^ redirectDomain = redirectUri->Host->ToLower();
                if (originalDomain == redirectDomain || redirectDomain->StartsWith("www.") && redirectDomain->Substring(4) == originalDomain) {
                    hasRedirect = false;
                }
            }
        }

        response->Close();
        return hasRedirect;
    }
    catch (Exception^) {
        return false;
    }
}

std::string PhishingDetector::CheckDomainAge(const std::string& url) {
    try {
        // Витягуємо домен із URL
        std::string domain = url;
        if (domain.find("http://") == 0) domain = domain.substr(7);
        if (domain.find("https://") == 0) domain = domain.substr(8);
        size_t slashPos = domain.find('/');
        if (slashPos != std::string::npos) domain = domain.substr(0, slashPos);

        // Конвертація std::string у System::String
        String^ managedDomain = gcnew String(domain.c_str());

        // Підключення до WHOIS-сервера
        TcpClient^ client = gcnew TcpClient();
        client->Connect("whois.iana.org", 43);
        Stream^ stream = client->GetStream();

        // Надсилаємо запит
        String^ queryStr = String::Concat(managedDomain, "\r\n");
        array<Byte>^ query = Encoding::ASCII->GetBytes(queryStr);
        stream->Write(query, 0, query->Length);

        // Читаємо відповідь
        array<Byte>^ buffer = gcnew array<Byte>(4096);
        int bytesRead = stream->Read(buffer, 0, buffer->Length);
        String^ response = Encoding::ASCII->GetString(buffer, 0, bytesRead);

        // Закриваємо з’єднання
        stream->Close();
        client->Close();

        // Парсимо відповідь для пошуку дати створення
        std::string responseStr;
        array<Char>^ responseChars = response->ToCharArray();
        for (int i = 0; i < responseChars->Length; ++i) {
            responseStr += static_cast<char>(responseChars[i]);
        }

        std::string creationDate;
        size_t pos = responseStr.find("created:");
        if (pos == std::string::npos) {
            pos = responseStr.find("Creation Date:");
        }
        if (pos != std::string::npos) {
            creationDate = responseStr.substr(pos + (responseStr[pos] == 'c' ? 9 : 14), 10);
        }

        if (creationDate.empty()) {
            return "Не вдалося отримати дату створення домену.\n";
        }

        return std::string("Дата створення домену: ") + creationDate + "\n";
    }
    catch (Exception^ ex) {
        std::string errorMsg;
        array<Char>^ errorChars = ex->Message->ToCharArray();
        for (int i = 0; i < errorChars->Length; ++i) {
            errorMsg += static_cast<char>(errorChars[i]);
        }
        return std::string("Помилка підключення до WHOIS-сервера: ") + errorMsg + "\n";
    }
}

std::string PhishingDetector::CheckSSLCertificate(const std::string& url) {
    try {
        // Конвертація std::string у System::String
        if (url.length() > static_cast<size_t>(Int32::MaxValue)) {
            return "URL занадто довгий для перевірки SSL.\n";
        }
        array<Char>^ chars = gcnew array<Char>(static_cast<int>(url.length()));
        for (size_t i = 0; i < url.length(); ++i) {
            chars[i] = url[i];
        }
        String^ managedUrl = gcnew String(chars);

        // Створення HTTPS-запиту
        HttpWebRequest^ request = (HttpWebRequest^)WebRequest::Create(managedUrl);
        request->Method = "HEAD";
        request->Timeout = 5000;

        HttpWebResponse^ response = (HttpWebResponse^)request->GetResponse();
        response->Close();

        // Отримуємо сертифікат
        ServicePoint^ sp = request->ServicePoint;
        X509Certificate^ cert = sp->Certificate;
        if (cert == nullptr) {
            return "SSL-сертифікат не знайдено.\n";
        }

        // Витягуємо дату закінчення дії сертифіката
        String^ expiryDate = cert->GetExpirationDateString();
        std::string expiryDateStr;
        array<Char>^ expiryChars = expiryDate->ToCharArray();
        for (int i = 0; i < expiryChars->Length; ++i) {
            expiryDateStr += static_cast<char>(expiryChars[i]);
        }

        // Перевіряємо, чи сертифікат ще дійсний
        DateTime expiry = DateTime::Parse(expiryDate);
        bool isValid = expiry > DateTime::Now;

        return std::string("SSL-сертифікат: ") + (isValid ? "Дійсний" : "Недійсний") + ", закінчується " + expiryDateStr + "\n";
    }
    catch (Exception^ ex) {
        std::string errorMsg;
        array<Char>^ errorChars = ex->Message->ToCharArray();
        for (int i = 0; i < errorChars->Length; ++i) {
            errorMsg += static_cast<char>(errorChars[i]);
        }
        return std::string("Помилка перевірки SSL-сертифіката: ") + errorMsg + "\n";
    }
}

bool PhishingDetector::IsBlacklisted(const std::string& url) {
    // Витягуємо домен
    std::string domain = url;
    if (domain.find("http://") == 0) domain = domain.substr(7);
    if (domain.find("https://") == 0) domain = domain.substr(8);
    size_t slashPos = domain.find('/');
    if (slashPos != std::string::npos) domain = domain.substr(0, slashPos);

    // Чорний список, включаючи реальний фішинговий домен
    std::vector<std::string> blacklist = {
        "phishingsite.com",
        "fakebank.com",
        "malicioussite.org",
        "paypal-secure-login.com" // Реальний приклад фішингового домену
    };

    std::string lowerDomain = domain;
    std::transform(lowerDomain.begin(), lowerDomain.end(), lowerDomain.begin(), ::tolower);
    for (const auto& blacklisted : blacklist) {
        if (lowerDomain == blacklisted) {
            return true;
        }
    }
    return false;
}

void PhishingDetector::LogResult(const std::string& url, const std::string& result) {
    try {
        std::ofstream logFile("log.txt", std::ios::app);
        if (logFile.is_open()) {
            // Отримуємо поточний час
            std::time_t now = std::time(nullptr);
            std::tm tm;
            localtime_s(&tm, &now);
            std::stringstream timeStr;
            timeStr << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");

            logFile << "[" << timeStr.str() << "] Перевірка: " << url << "\n";
            logFile << result << "\n";
            logFile << "----------------------------------------\n";
            logFile.close();
        }
    }
    catch (...) {
        // Пропускаємо помилки логування
    }
}