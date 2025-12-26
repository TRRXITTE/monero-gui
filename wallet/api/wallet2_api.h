// TRAAITT Compatibility Stub for Monero wallet2_api.h
// This is a minimal stub to allow compilation of Monero GUI code with TRAAITT
// Actual wallet functionality needs to be implemented using TRAAITT WalletBackend

#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <functional>
#include <set>
#include <ctime>
#include <tuple>

namespace Monero {

// Forward declarations
class Wallet;
class WalletManager;
class WalletManagerFactory;
class PendingTransaction;
class UnsignedTransaction;
class TransactionHistory;
class TransactionInfo;
class AddressBook;
class Subaddress;
class SubaddressAccount;

// Optional type implementation (C++14 compatible)
struct nullopt_t { explicit nullopt_t() {} };

template<typename T>
class optional {
private:
    bool has_value_;
    union {
        char dummy_;
        T value_;
    };
public:
    optional() : has_value_(false), dummy_() {}
    optional(nullopt_t) : has_value_(false), dummy_() {}
    optional(const T& val) : has_value_(true), value_(val) {}
    optional(T&& val) : has_value_(true), value_(std::move(val)) {}
    optional(const optional& other) : has_value_(other.has_value_) {
        if (has_value_) new (&value_) T(other.value_);
    }
    optional& operator=(const optional& other) {
        if (this != &other) {
            if (has_value_) value_.~T();
            has_value_ = other.has_value_;
            if (has_value_) new (&value_) T(other.value_);
        }
        return *this;
    }
    ~optional() { if (has_value_) value_.~T(); }

    explicit operator bool() const { return has_value_; }
    bool has_value() const { return has_value_; }
    const T& value() const { return value_; }
    T& value() { return value_; }
    const T* operator->() const { return &value_; }
    T* operator->() { return &value_; }
    const T& operator*() const { return value_; }
    T& operator*() { return value_; }
};

const nullopt_t nullopt{};

// Network types
enum NetworkType {
    MAINNET = 0,
    TESTNET = 1,
    STAGENET = 2
};

// Wallet listener interface
struct WalletListener {
    virtual ~WalletListener() = default;
    virtual void moneySpent(const std::string &txId, uint64_t amount) {}
    virtual void moneyReceived(const std::string &txId, uint64_t amount) {}
    virtual void unconfirmedMoneyReceived(const std::string &txId, uint64_t amount) {}
    virtual void newBlock(uint64_t height) {}
    virtual void updated() {}
    virtual void refreshed(bool success) {}
    virtual void refreshed() {}
    virtual void onDeviceButtonRequest(uint64_t code) {}
    virtual void onDeviceButtonPressed() {}
    virtual Monero::optional<std::string> onDevicePassphraseRequest(bool & on_device) { on_device = false; return nullopt; }
};

// Pending Transaction
class PendingTransaction {
public:
    enum Status {
        Status_Ok,
        Status_Error,
        Status_Critical
    };

    enum Priority {
        Priority_Default = 0,
        Priority_Low = 1,
        Priority_Medium = 2,
        Priority_High = 3
    };

    virtual ~PendingTransaction() = default;
    virtual int status() const { return Status_Ok; }
    virtual std::string errorString() const { return ""; }
    virtual bool commit(const std::string &filename = "", bool overwrite = false) { return true; }
    virtual uint64_t amount() const { return 0; }
    virtual uint64_t dust() const { return 0; }
    virtual uint64_t fee() const { return 0; }
    virtual std::vector<std::string> txid() const { return {}; }
    virtual uint64_t txCount() const { return 0; }
    virtual std::vector<std::set<uint32_t>> subaddrIndices() const { return {}; }
};

// Unsigned Transaction
class UnsignedTransaction {
public:
    enum Status {
        Status_Ok,
        Status_Error,
        Status_Critical
    };

    virtual ~UnsignedTransaction() = default;
    virtual int status() const { return Status_Ok; }
    virtual std::string errorString() const { return ""; }
    virtual std::vector<uint64_t> amount() const { return {}; }
    virtual std::vector<uint64_t> fee() const { return {}; }
    virtual std::vector<uint64_t> mixin() const { return {}; }
    virtual std::string confirmationMessage() const { return ""; }
    virtual std::vector<std::string> paymentId() const { return {}; }
    virtual std::vector<std::string> recipientAddress() const { return {}; }
    virtual uint64_t minMixinCount() const { return 0; }
    virtual uint64_t txCount() const { return 0; }
    virtual bool sign(const std::string &signedFileName) { return true; }
};

// Transfer structure
struct Transfer {
    uint64_t amount;
    std::string address;
};

// Transaction Info
class TransactionInfo {
public:
    enum Direction {
        Direction_In,
        Direction_Out
    };

    virtual ~TransactionInfo() = default;
    virtual int direction() const { return Direction_In; }
    virtual bool isPending() const { return false; }
    virtual bool isFailed() const { return false; }
    virtual bool isCoinbase() const { return false; }
    virtual uint64_t amount() const { return 0; }
    virtual uint64_t fee() const { return 0; }
    virtual uint64_t blockHeight() const { return 0; }
    virtual std::string description() const { return ""; }
    virtual std::set<uint32_t> subaddrIndex() const { return {}; }
    virtual uint32_t subaddrAccount() const { return 0; }
    virtual std::string label() const { return ""; }
    virtual uint64_t confirmations() const { return 0; }
    virtual uint64_t unlockTime() const { return 0; }
    virtual std::string hash() const { return ""; }
    virtual std::time_t timestamp() const { return 0; }
    virtual std::string paymentId() const { return ""; }
    virtual const std::vector<Transfer>& transfers() const { static std::vector<Transfer> empty; return empty; }
};

// Transaction History
class TransactionHistory {
public:
    virtual ~TransactionHistory() = default;
    virtual int count() const { return 0; }
    virtual TransactionInfo * transaction(int index) const { return nullptr; }
    virtual TransactionInfo * transaction(const std::string &id) const { return nullptr; }
    virtual std::vector<TransactionInfo*> getAll() const { return {}; }
    virtual void refresh() {}
    virtual void setTxNote(const std::string &txid, const std::string &note) {}
};

// Address Book Entry
struct AddressBookRow {
    std::string m_address;
    std::string m_paymentId;
    std::string m_description;
    size_t m_index;

    // Getter methods
    std::string getAddress() const { return m_address; }
    std::string getPaymentId() const { return m_paymentId; }
    std::string getDescription() const { return m_description; }
    size_t getRowId() const { return m_index; }
};

// Address Book
class AddressBook {
public:
    virtual ~AddressBook() = default;
    virtual std::vector<AddressBookRow*> getAll() const { return {}; }
    virtual bool addRow(const std::string &dst_addr, const std::string &payment_id, const std::string &description) { return true; }
    virtual bool deleteRow(size_t rowId) { return true; }
    virtual bool setDescription(size_t index, const std::string &description) { return true; }
    virtual void refresh() {}
    virtual std::string errorString() const { return ""; }
    virtual int errorCode() const { return 0; }
    virtual int lookupPaymentID(const std::string &payment_id) const { return -1; }
};

// Subaddress Row
struct SubaddressRow {
    size_t m_index;
    std::string m_address;
    std::string m_label;

    std::string getAddress() const { return m_address; }
    std::string getLabel() const { return m_label; }
    size_t getRowId() const { return m_index; }
};

// Subaddress
class Subaddress {
public:
    virtual ~Subaddress() = default;
    virtual std::vector<SubaddressRow*> getAll() const { return {}; }
    virtual void addRow(uint32_t accountIndex, const std::string &label) {}
    virtual void setLabel(uint32_t accountIndex, uint32_t addressIndex, const std::string &label) {}
    virtual void refresh(uint32_t accountIndex) {}
};

// Subaddress Account Row
struct SubaddressAccountRow {
    size_t m_index;
    std::string m_address;
    std::string m_label;
    uint64_t m_balance;
    uint64_t m_unlockedBalance;

    std::string getAddress() const { return m_address; }
    std::string getLabel() const { return m_label; }
    std::string getBalance() const { return std::to_string(m_balance); }
    std::string getUnlockedBalance() const { return std::to_string(m_unlockedBalance); }
};

// Subaddress Account
class SubaddressAccount {
public:
    virtual ~SubaddressAccount() = default;
    virtual std::vector<SubaddressAccountRow*> getAll() const { return {}; }
    virtual void addRow(const std::string &label) {}
    virtual void setLabel(uint32_t accountIndex, const std::string &label) {}
    virtual void refresh() {}
};

// Wallet class
class Wallet {
public:
    enum Status {
        Status_Ok,
        Status_Error,
        Status_Critical
    };

    enum ConnectionStatus {
        ConnectionStatus_Disconnected,
        ConnectionStatus_Connected,
        ConnectionStatus_WrongVersion
    };

    enum BackgroundSyncType {
        BackgroundSync_Off,
        BackgroundSync_ReusePassword,
        BackgroundSync_CustomPassword
    };

    enum Device {
        Device_Software = 0,
        Device_Ledger = 1,
        Device_Trezor = 2
    };

    virtual ~Wallet() = default;

    // Basic wallet operations
    virtual std::string seed(const std::string &seed_offset = "") const { return ""; }
    virtual std::string getSeedLanguage() const { return "English"; }
    virtual void setSeedLanguage(const std::string &arg) {}
    virtual int status() const { return Status_Ok; }
    virtual std::string errorString() const { return ""; }
    virtual bool setPassword(const std::string &password) { return true; }
    virtual bool setPasswordNoCallback(const std::string &password) { return true; }
    virtual std::string address(uint32_t accountIndex = 0, uint32_t addressIndex = 0) const { return ""; }
    virtual std::string path() const { return ""; }
    virtual NetworkType nettype() const { return MAINNET; }
    virtual bool testnet() const { return false; }
    virtual bool stagenet() const { return false; }
    virtual std::string mainAddress() const { return ""; }

    // Balance and synchronization
    virtual uint64_t balance(uint32_t accountIndex = 0) const { return 0; }
    virtual uint64_t unlockedBalance(uint32_t accountIndex = 0) const { return 0; }
    virtual uint64_t blockChainHeight() const { return 0; }
    virtual uint64_t approximateBlockChainHeight() const { return 0; }
    virtual uint64_t daemonBlockChainHeight() const { return 0; }
    virtual uint64_t daemonBlockChainTargetHeight() const { return 0; }
    virtual bool synchronized() const { return false; }
    virtual bool refresh() { return true; }
    virtual void refreshAsync() {}
    virtual void startRefresh() {}
    virtual void pauseRefresh() {}
    virtual bool isBackgroundSyncing() const { return false; }
    virtual bool isBackgroundWallet() const { return false; }
    virtual bool startBackgroundSync() { return true; }
    virtual bool stopBackgroundSync(const std::string &password = "") { return true; }
    virtual BackgroundSyncType getBackgroundSyncType() const { return BackgroundSync_Off; }

    // Transaction operations
    virtual PendingTransaction * createTransaction(const std::string &dst_addr, const std::string &payment_id,
                                                    uint64_t amount, uint32_t mixin_count,
                                                    PendingTransaction::Priority priority = PendingTransaction::Priority_Default,
                                                    uint32_t subaddr_account = 0,
                                                    std::set<uint32_t> subaddr_indices = {}) { return nullptr; }
    virtual PendingTransaction * createTransaction(const std::string &dst_addr, const std::string &payment_id,
                                                    optional<uint64_t> amount, uint32_t mixin_count,
                                                    PendingTransaction::Priority priority = PendingTransaction::Priority_Default,
                                                    uint32_t subaddr_account = 0,
                                                    std::set<uint32_t> subaddr_indices = {}) { return nullptr; }
    virtual PendingTransaction * createSweepUnmixableTransaction() { return nullptr; }
    virtual void disposeTransaction(PendingTransaction * t) {}
    virtual UnsignedTransaction * loadUnsignedTx(const std::string &unsigned_filename) { return nullptr; }
    virtual bool submitTransaction(const std::string &fileName) { return true; }
    virtual void disposeTransaction(UnsignedTransaction * t) {}

    // History and address book
    virtual TransactionHistory * history() { return nullptr; }
    virtual AddressBook * addressBook() { return nullptr; }
    virtual Subaddress * subaddress() { return nullptr; }
    virtual SubaddressAccount * subaddressAccount() { return nullptr; }

    // Keys
    virtual std::string secretViewKey() const { return ""; }
    virtual std::string publicViewKey() const { return ""; }
    virtual std::string secretSpendKey() const { return ""; }
    virtual std::string publicSpendKey() const { return ""; }
    virtual std::string publicMultisigSignerKey() const { return ""; }

    // Daemon connection
    virtual bool init(const std::string &daemon_address, uint64_t upper_transaction_size_limit = 0, const std::string &daemon_username = "", const std::string &daemon_password = "", bool use_ssl = false, bool lightWallet = false, const std::string &proxy_address = "") { return true; }
    virtual bool connectToDaemon() { return true; }
    virtual ConnectionStatus connected() const { return ConnectionStatus_Disconnected; }
    virtual void setTrustedDaemon(bool arg) {}
    virtual bool trustedDaemon() const { return false; }
    virtual bool setDaemon(const std::string &address) { return true; }
    virtual std::string getDaemonAddress() const { return ""; }
    virtual uint64_t getRefreshFromBlockHeight() const { return 0; }
    virtual void setRefreshFromBlockHeight(uint64_t refresh_from_block_height) {}
    virtual void setRecoveringFromSeed(bool recoveringFromSeed) {}
    virtual void setRecoveringFromDevice(bool recoveringFromDevice) {}
    virtual bool setProxy(const std::string &address) { return true; }
    virtual Device getDeviceType() const { return Device_Software; }
    virtual bool watchOnly() const { return false; }

    // Listener
    virtual void setListener(WalletListener * l) {}

    // Store/restore
    virtual bool store(const std::string &path = "") { return true; }
    virtual std::string filename() const { return ""; }
    virtual std::string keysFilename() const { return ""; }

    // Miscellaneous
    virtual bool rescanSpent() { return true; }
    virtual bool rescanBlockchain() { return true; }
    virtual void setDefaultMixin(uint32_t arg) {}
    virtual uint32_t defaultMixin() const { return 0; }
    virtual bool setCacheAttribute(const std::string &key, const std::string &val) { return true; }
    virtual std::string getCacheAttribute(const std::string &key) const { return ""; }
    virtual bool setUserNote(const std::string &txid, const std::string &note) { return true; }
    virtual std::string getUserNote(const std::string &txid) const { return ""; }
    virtual std::string getTxKey(const std::string &txid) const { return ""; }
    virtual bool checkTxKey(const std::string &txid, std::string tx_key, const std::string &address, uint64_t &received, bool &in_pool, uint64_t &confirmations) { return false; }
    virtual std::string getTxProof(const std::string &txid, const std::string &address, const std::string &message) const { return ""; }
    virtual bool checkTxProof(const std::string &txid, const std::string &address, const std::string &message, const std::string &signature, bool &good, uint64_t &received, bool &in_pool, uint64_t &confirmations) { return false; }
    virtual std::string getSpendProof(const std::string &txid, const std::string &message) const { return ""; }
    virtual bool checkSpendProof(const std::string &txid, const std::string &message, const std::string &signature, bool &good) const { return false; }
    virtual std::string getReserveProof(bool all, uint32_t account_index, uint64_t amount, const std::string &message) const { return ""; }
    virtual bool checkReserveProof(const std::string &address, const std::string &message, const std::string &signature, bool &good, uint64_t &total, uint64_t &spent) const { return false; }
    virtual std::string signMessage(const std::string &message, const std::string &address = "") { return ""; }
    virtual bool verifySignedMessage(const std::string &message, const std::string &address, const std::string &signature) const { return false; }
    virtual std::string signMultisigParticipant(const std::string &message) const { return ""; }
    virtual bool verifyMessageWithPublicKey(const std::string &message, const std::string &publicKey, const std::string &signature) const { return false; }
    virtual bool parse_uri(const std::string &uri, std::string &address, std::string &payment_id, uint64_t &amount, std::string &tx_description, std::string &recipient_name, std::vector<std::string> &unknown_parameters, std::string &error) { return false; }
    virtual std::string make_uri(const std::string &address, const std::string &payment_id, uint64_t amount, const std::string &tx_description, const std::string &recipient_name, std::string &error) const { return ""; }
    virtual std::string getDefaultDataDir() const { return ""; }
    virtual bool lightWalletLogin(bool &isNewWallet) const { return false; }
    virtual bool lightWalletImportWalletRequest(std::string &payment_id, uint64_t &fee, bool &new_request, bool &request_fulfilled, std::string &payment_address, std::string &status) { return false; }

    // Subaddress management
    virtual uint64_t balanceAll() const { return 0; }
    virtual uint64_t unlockedBalanceAll() const { return 0; }
    virtual void addSubaddressAccount(const std::string& label) {}
    virtual size_t numSubaddressAccounts() const { return 0; }
    virtual size_t numSubaddresses(uint32_t accountIndex) const { return 0; }
    virtual void addSubaddress(uint32_t accountIndex, const std::string& label) {}
    virtual std::string getSubaddressLabel(uint32_t accountIndex, uint32_t addressIndex) const { return ""; }
    virtual void setSubaddressLabel(uint32_t accountIndex, uint32_t addressIndex, const std::string &label) {}

    // Device operations
    virtual bool deviceShowAddress(uint32_t accountIndex, uint32_t addressIndex, const std::string &paymentId) { return false; }
    virtual bool createWatchOnly(const std::string &path, const std::string &password, const std::string &language) const { return false; }

    // Import/Export operations
    virtual bool exportKeyImages(const std::string &filename, bool all = false) { return true; }
    virtual bool importKeyImages(const std::string &filename) { return true; }
    virtual bool exportOutputs(const std::string &filename, bool all = false) { return true; }
    virtual bool importOutputs(const std::string &filename) { return true; }
    virtual bool scanTransactions(const std::vector<std::string> &txids) { return true; }

    // Multi-destination transactions
    virtual PendingTransaction * createTransactionMultDest(const std::vector<std::string> &dst_addr, const std::string &payment_id,
                                                            const std::vector<uint64_t> &amount, uint32_t mixin_count,
                                                            PendingTransaction::Priority priority = PendingTransaction::Priority_Default,
                                                            uint32_t subaddr_account = 0,
                                                            std::set<uint32_t> subaddr_indices = {}) { return nullptr; }

    // Background sync
    virtual bool setupBackgroundSync(const BackgroundSyncType &backgroundSyncType, const std::string &wallet_password, const optional<std::string> &background_cache_password) { return true; }

    // Logging (static methods for Wallet namespace)
    static void debug(const std::string &category, const std::string &str) {}
    static void info(const std::string &category, const std::string &str) {}
    static void warning(const std::string &category, const std::string &str) {}
    static void error(const std::string &category, const std::string &str) {}

    // Static validation and utility methods
    static uint64_t amountFromString(const std::string &amount) { return 0; }
    static uint64_t amountFromDouble(double amount) { return 0; }
    static bool paymentIdValid(const std::string &payment_id) { return true; }
    static bool addressValid(const std::string &address, NetworkType nettype) { return true; }
    static bool keyValid(const std::string &key, const std::string &address, bool isViewKey, NetworkType nettype, std::string &error) { return true; }
    static std::string paymentIdFromAddress(const std::string &address, NetworkType nettype) { return ""; }
    static std::string displayAmount(uint64_t amount) { return std::to_string(amount); }
    static std::string genPaymentId() { return ""; }
    static uint64_t maximumAllowedAmount() { return 0; }
    static void init(const char *argv0, const char *default_log_base_name, const std::string &log_path, bool console) {}

    // Transaction estimation and advanced features
    virtual uint64_t estimateTransactionFee(const std::vector<std::string> &destinations, const std::vector<uint64_t> &amounts, PendingTransaction::Priority priority) const { return 0; }
    virtual uint64_t estimateTransactionFee(const std::vector<std::pair<std::string, uint64_t>> &destinations, PendingTransaction::Priority priority) const { return 0; }
    virtual std::string integratedAddress(const std::string &payment_id) const { return ""; }
    virtual bool useForkRules(uint8_t version, int64_t earlyBlocks) const { return false; }
    virtual bool getRing(const std::string &key_image, std::vector<uint64_t> &ring) const { return false; }
    virtual bool getRings(const std::string &txid, std::vector<std::pair<std::string, std::vector<uint64_t>>> &rings) const { return false; }
    virtual bool setRing(const std::string &key_image, const std::vector<uint64_t> &ring, bool relative) { return false; }
    virtual void segregatePreForkOutputs(bool segregate) {}
    virtual void segregationHeight(uint64_t height) {}
    virtual void keyReuseMitigation2(bool mitigation) {}
    virtual void stop() {}
};

// Wallet Manager
class WalletManager {
public:
    enum LogLevel {
        LogLevel_Silent = -1,
        LogLevel_0 = 0,
        LogLevel_1 = 1,
        LogLevel_2 = 2,
        LogLevel_3 = 3,
        LogLevel_4 = 4,
        LogLevel_Min = LogLevel_Silent,
        LogLevel_Max = LogLevel_4
    };

    virtual ~WalletManager() = default;

    // Wallet creation/opening
    virtual Wallet * createWallet(const std::string &path, const std::string &password,
                                   const std::string &language, NetworkType nettype = MAINNET, uint64_t kdf_rounds = 1) { return nullptr; }
    virtual Wallet * openWallet(const std::string &path, const std::string &password, NetworkType nettype = MAINNET, uint64_t kdf_rounds = 1, WalletListener *listener = nullptr) { return nullptr; }
    virtual Wallet * recoveryWallet(const std::string &path, const std::string &password, const std::string &mnemonic,
                                     NetworkType nettype = MAINNET, uint64_t restoreHeight = 0, uint64_t kdf_rounds = 1,
                                     const std::string &seed_offset = "") { return nullptr; }
    virtual Wallet * createWalletFromKeys(const std::string &path, const std::string &password, const std::string &language,
                                           NetworkType nettype, uint64_t restoreHeight,
                                           const std::string &addressString, const std::string &viewKeyString,
                                           const std::string &spendKeyString = "", uint64_t kdf_rounds = 1) { return nullptr; }
    virtual Wallet * createWalletFromDevice(const std::string &path, const std::string &password, NetworkType nettype,
                                             const std::string &deviceName, uint64_t restoreHeight = 0,
                                             const std::string &subaddressLookahead = "", uint64_t kdf_rounds = 1, WalletListener *listener = nullptr) { return nullptr; }

    virtual bool closeWallet(Wallet *wallet, bool store = true) { return true; }
    virtual bool walletExists(const std::string &path) { return true; }  // Changed to true to bypass wizard
    virtual bool verifyWalletPassword(const std::string &keys_file_name, const std::string &password, bool no_spend_key, uint64_t kdf_rounds = 1) const { return true; }
    virtual bool queryWalletDevice(Wallet::Device & device_type, const std::string &keys_file_name, const std::string &password, uint64_t kdf_rounds = 1) const { return false; }
    virtual std::vector<std::string> findWallets(const std::string &path) { return {}; }
    virtual std::string errorString() const { return ""; }
    virtual void setDaemonAddress(const std::string &address) {}
    virtual bool connected(uint32_t *version = nullptr) { return false; }
    virtual uint64_t blockchainHeight() { return 0; }
    virtual uint64_t blockchainTargetHeight() { return 0; }
    virtual uint64_t networkDifficulty() { return 0; }
    virtual double miningHashRate() { return 0.0; }
    virtual uint64_t blockTarget() { return 0; }
    virtual bool isMining() { return false; }
    virtual bool startMining(const std::string &address, uint32_t threads = 1, bool background_mining = false, bool ignore_battery = true) { return false; }
    virtual bool stopMining() { return false; }
    virtual std::string resolveOpenAlias(const std::string &address, bool &dnssec_valid) const { return ""; }

    // Logging
    virtual void setLogLevel(int level) {}
    virtual void setLogCategories(const std::string &categories) {}

    // Proxy and updates
    virtual bool setProxy(const std::string &address) { return false; }
    static std::tuple<bool, std::string, std::string, std::string, std::string> checkUpdates(const std::string &software, const std::string &subdir, const char *buildtag = nullptr, const char *current_version = nullptr) {
        return std::make_tuple(false, "", "", "", "");
    }
};

// Forward declaration
WalletManager * WalletManagerFactory_getWalletManager();

// Wallet Manager Factory
class WalletManagerFactory {
public:
    enum LogLevel {
        LogLevel_Silent = -1,
        LogLevel_0 = 0,
        LogLevel_1 = 1,
        LogLevel_2 = 2,
        LogLevel_3 = 3,
        LogLevel_4 = 4,
        LogLevel_Min = LogLevel_Silent,
        LogLevel_Max = LogLevel_4
    };

    static WalletManager * getWalletManager() {
        return WalletManagerFactory_getWalletManager();
    }
    static void setLogLevel(int level) {}
    static void setLogCategories(const std::string &categories) {}
};

// Utils namespace
class Utils {
public:
    static void onStartup() {}
    static bool isAddressLocal(const std::string &address) { return false; }
};

// Concrete stub wallet implementation for testing
class StubWallet : public Wallet {
public:
    StubWallet() = default;
    virtual ~StubWallet() = default;

    // Override critical methods to prevent crashes
    std::string address(uint32_t accountIndex = 0, uint32_t addressIndex = 0) const override {
        return "TRAAITT1234567890abcdefghijklmnopqrstuvwxyz1234567890";
    }
    std::string seed(const std::string &seed_offset = "") const override { return ""; }
    std::string getSeedLanguage() const override { return "English"; }
    void setSeedLanguage(const std::string &arg) override {}
    int status() const override { return Status_Ok; }
    std::string errorString() const override { return ""; }
    std::string path() const override { return "/tmp/stub_wallet"; }
    NetworkType nettype() const override { return MAINNET; }
    bool setPassword(const std::string &password) override { return true; }
    bool store(const std::string &path = "") override { return true; }
    bool init(const std::string &daemon_address, uint64_t upper_transaction_size_limit = 0,
              const std::string &daemon_username = "", const std::string &daemon_password = "",
              bool use_ssl = false, bool lightWallet = false, const std::string &proxy_address = "") override { return true; }
};

// Concrete stub wallet manager implementation
class StubWalletManager : public WalletManager {
private:
    StubWallet* m_stubWallet = nullptr;
public:
    StubWalletManager() : m_stubWallet(new StubWallet()) {}
    virtual ~StubWalletManager() { delete m_stubWallet; }

    Wallet * openWallet(const std::string &path, const std::string &password,
                       NetworkType nettype = MAINNET, uint64_t kdf_rounds = 1,
                       WalletListener *listener = nullptr) override {
        return m_stubWallet;
    }

    Wallet * createWallet(const std::string &path, const std::string &password,
                         const std::string &language, NetworkType nettype = MAINNET,
                         uint64_t kdf_rounds = 1) override {
        return m_stubWallet;
    }
};

// Global singleton implementation
inline WalletManager * WalletManagerFactory_getWalletManager() {
    static StubWalletManager instance;
    return &instance;
}

} // namespace Monero
