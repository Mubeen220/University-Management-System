#pragma once
#include <iosfwd>
#include <string>

struct Credentials {
    std::string user;
    std::string password;
};

// Reads AU_PORTAL_USER and AU_PORTAL_PASSWORD, or falls back to the demo login.
Credentials credentialsFromEnvironment();

void runPortal(std::istream& in, std::ostream& out, const std::string& dataDir, const Credentials& login);
