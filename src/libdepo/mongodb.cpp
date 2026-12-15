#include "mongodb.h"

using namespace depo::db;

 MongoInstance* MongoInstance::get() {
    std::call_once(m_flag, initMongoInstance);
    return m_MongoInstance;
}


void MongoInstance::initMongoInstance() { m_MongoInstance = new MongoInstance(); }


MongoInstance* MongoInstance::m_MongoInstance = nullptr;
std::once_flag MongoInstance::m_flag;
mongocxx::instance MongoInstance::m_instance;



Connection::Connection(
        std::string_view user,
        std::string_view passwd,
        std::string_view host,
        std::string_view port,
        std::string_view options)
        :m_user{user}, m_passwd{passwd}, m_host{host}, m_port{port}, m_options{options}
    {
        constexpr std::string_view defaultReadOnlyUser = "deporo";
        constexpr std::string_view defaultReadOnlyPass = "FearTheOldBlood";

        resolve(m_user, "DEPO_USER_NAME", defaultReadOnlyUser);

        if (m_user == defaultReadOnlyUser) {
            logger().put(LogLevel::WARNING, "DEPO_USER_NAME not set, switching to default user", defaultReadOnlyUser);
            m_passwd = defaultReadOnlyPass;
            logger().put(LogLevel::WARNING, m_user, "logged in read-only mode");
        } else {
            resolve(m_passwd, "DEPO_USER_PASSWD", "");
            if (m_passwd.empty()) {
                logger().put(LogLevel::WARNING, "DEPO_USER_PASSWD not set, falling back to read-only user", defaultReadOnlyUser);
                m_user = defaultReadOnlyUser;
                m_passwd = defaultReadOnlyPass;
            } else {
                logger().put(LogLevel::DEBUG, "user", m_user, "configured");
            }
        }

        resolve(m_host, "DEPO_SERVER_HOSTNAME", "localhost");
        resolve(m_port, "DEPO_SERVER_PORT", "27017");
        m_instance = MongoInstance::get();
        m_client = mongocxx::client{mongocxx::uri{collectURI(false)}};
        logger().put(LogLevel::DEBUG, "connecting uri:", collectURI(true));

    }

void Connection::resolve(std::string& field, std::string_view var, std::string_view defValue) const {
    if (field.empty())
    {
        field = depo::util::getEnvOrDefault(var, defValue);
        if (field == defValue)
        {
            logger().put(LogLevel::DEBUG, var , "not set, using default value", defValue);
        }
    }

}
[[nodiscard]] mongocxx::database Connection::db(const std::string& db) const {
    return m_client.database(db);
}

Connection::~Connection() = default;

std::string Connection::collectURI(bool hidePasswd) const {
    std::ostringstream buffer;
    buffer << "mongodb://" << m_user << ":"
    << (hidePasswd? "******" : depo::util::percentEncodeReservedAscii(m_passwd))
    << "@" << m_host << ":" << m_port << "/store?authSource=admin";
    if (!m_options.empty()) {
        if (m_options.front() != '&' && m_options.front() != '?') {
            buffer << '&';
        }
        buffer << m_options;
    }
    return buffer.str();
}
