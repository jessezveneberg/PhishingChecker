#pragma once
#include <string>

class PhishingDetector {
public:
    std::string CheckPhishing(const std::string& url);
    std::string CheckFile(const std::string& filePath);
    std::string CheckEmail(const std::string& emailPath);

private:
    bool IsShortenedUrl(const std::string& url);
    bool HasRedirect(const std::string& url);
    std::string CheckDomainAge(const std::string& url);
    std::string CheckSSLCertificate(const std::string& url);
    bool IsBlacklisted(const std::string& url);
    void LogResult(const std::string& url, const std::string& result);
};