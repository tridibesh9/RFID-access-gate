/**
 * RfidReader.cpp
 *
 * Implementation of RFID reader functionality.
 */

#include "RfidReader.h"

/**
 * Constructor
 */
RfidReader::RfidReader() {
    _mfrc522 = nullptr;
    _lastUid = "";
    _lastReadTime = 0;
    _debounceTime = RFID_DEBOUNCE_TIME;
    _isInitialized = false;
}

/**
 * Initialize RFID reader
 */
bool RfidReader::begin() {
    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║    RFID Reader Initialization         ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");

    // Initialize SPI bus
    SPI.begin(RFID_SCK_PIN, RFID_MISO_PIN, RFID_MOSI_PIN);
    DEBUG_PRINTLN("✓ SPI bus initialized");

    // Create MFRC522 instance
    _mfrc522 = new MFRC522(RFID_SDA_PIN, RFID_RST_PIN);

    if (_mfrc522 == nullptr) {
        DEBUG_PRINTLN("✗ Failed to create MFRC522 instance!");
        return false;
    }

    // Initialize MFRC522
    _mfrc522->PCD_Init();
    delay(100);

    // Verify communication
    uint8_t version = _mfrc522->PCD_ReadRegister(MFRC522::VersionReg);

    DEBUG_PRINTF("MFRC522 Firmware Version: 0x%02X\n", version);

    // Check if we got a valid version
    // Common versions: 0x91, 0x92 (version 1.0, 2.0)
    if (version == 0x00 || version == 0xFF) {
        DEBUG_PRINTLN("✗ RFID reader not detected! Check wiring.");
        DEBUG_PRINTLN("Expected version: 0x91 or 0x92");
        DEBUG_PRINTF("Received version: 0x%02X\n", version);
        return false;
    }

    DEBUG_PRINTLN("✓ RFID reader initialized successfully");
    DEBUG_PRINTLN("\nPin Configuration:");
    DEBUG_PRINTF("  SDA (SS):  Pin %d\n", RFID_SDA_PIN);
    DEBUG_PRINTF("  SCK:       Pin %d\n", RFID_SCK_PIN);
    DEBUG_PRINTF("  MOSI:      Pin %d\n", RFID_MOSI_PIN);
    DEBUG_PRINTF("  MISO:      Pin %d\n", RFID_MISO_PIN);
    DEBUG_PRINTF("  RST:       Pin %d\n", RFID_RST_PIN);
    DEBUG_PRINTLN("═══════════════════════════════════════");

    // Show antenna details
    _mfrc522->PCD_SetAntennaGain(MFRC522::RxGain_max);
    DEBUG_PRINTLN("✓ Antenna gain set to maximum");

    _isInitialized = true;
    return true;
}

/**
 * Check for new RFID tag
 */
bool RfidReader::checkForTag() {
    if (!_isInitialized || _mfrc522 == nullptr) {
        return false;
    }

    // Check debounce time
    if (!_checkDebounce()) {
        return false;
    }

    // Reset the loop if no new card present on the sensor/reader
    if (!_mfrc522->PICC_IsNewCardPresent()) {
        return false;
    }

    // Verify if the NUID has been read
    if (!_mfrc522->PICC_ReadCardSerial()) {
        return false;
    }

    // A new card has been detected
    _lastReadTime = millis();

    // Get UID
    _lastUid = _uidToString(_mfrc522->uid.uidByte, _mfrc522->uid.size);

    // Get card type
    String cardType = _getPiccTypeName(_mfrc522->uid.sak);

    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║         RFID Card Detected            ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");
    DEBUG_PRINTF("UID:       %s\n", _lastUid.c_str());
    DEBUG_PRINTF("Card Type: %s\n", cardType.c_str());
    DEBUG_PRINTF("UID Size:  %d bytes\n", _mfrc522->uid.size);
    DEBUG_PRINTLN("═══════════════════════════════════════");

    // Halt PICC
    _mfrc522->PICC_HaltA();

    // Stop encryption on PCD
    _mfrc522->PCD_StopCrypto1();

    return true;
}

/**
 * Get the last scanned UID
 */
String RfidReader::getTagUid() {
    return _lastUid;
}

/**
 * Get UID as byte array
 */
uint8_t RfidReader::getTagUidBytes(uint8_t* buffer, uint8_t bufferSize) {
    if (_mfrc522 == nullptr || buffer == nullptr) {
        return 0;
    }

    uint8_t size = min(bufferSize, _mfrc522->uid.size);
    memcpy(buffer, _mfrc522->uid.uidByte, size);

    return size;
}

/**
 * Get card type
 */
String RfidReader::getCardType() {
    if (_mfrc522 == nullptr) {
        return "Unknown";
    }

    return _getPiccTypeName(_mfrc522->uid.sak);
}

/**
 * Check if reader is ready
 */
bool RfidReader::isReady() {
    return _isInitialized && (_mfrc522 != nullptr);
}

/**
 * Perform self-test
 */
bool RfidReader::selfTest() {
    if (_mfrc522 == nullptr) {
        return false;
    }

    DEBUG_PRINTLN("\nPerforming RFID reader self-test...");

    bool result = _mfrc522->PCD_PerformSelfTest();

    if (result) {
        DEBUG_PRINTLN("✓ Self-test passed");
        // Re-initialize after self-test
        _mfrc522->PCD_Init();
    } else {
        DEBUG_PRINTLN("✗ Self-test failed");
    }

    return result;
}

/**
 * Reset RFID reader
 */
void RfidReader::reset() {
    if (_mfrc522 != nullptr) {
        DEBUG_PRINTLN("Resetting RFID reader...");
        _mfrc522->PCD_Reset();
        delay(100);
        _mfrc522->PCD_Init();
        DEBUG_PRINTLN("✓ Reader reset complete");
    }
}

/**
 * Halt current card
 */
void RfidReader::halt() {
    if (_mfrc522 != nullptr) {
        _mfrc522->PICC_HaltA();
        _mfrc522->PCD_StopCrypto1();
    }
}

/**
 * Get firmware version
 */
uint8_t RfidReader::getFirmwareVersion() {
    if (_mfrc522 == nullptr) {
        return 0x00;
    }

    return _mfrc522->PCD_ReadRegister(MFRC522::VersionReg);
}

/**
 * Convert UID to string
 */
String RfidReader::_uidToString(byte* uid, byte size) {
    String uidString = "";

    for (byte i = 0; i < size; i++) {
        if (i > 0) {
            uidString += " ";
        }

        // Add leading zero if needed
        if (uid[i] < 0x10) {
            uidString += "0";
        }

        uidString += String(uid[i], HEX);
    }

    // Convert to uppercase
    uidString.toUpperCase();

    return uidString;
}

/**
 * Check debounce time
 */
bool RfidReader::_checkDebounce() {
    uint32_t currentTime = millis();

    // Check if debounce time has passed
    if (currentTime - _lastReadTime < _debounceTime) {
        return false;
    }

    return true;
}

/**
 * Get PICC type name
 */
String RfidReader::_getPiccTypeName(byte piccType) {
    switch (piccType) {
        case 0x04:
            return "MIFARE Classic 1K";
        case 0x02:
            return "MIFARE Classic 4K";
        case 0x08:
            return "MIFARE Classic 1K";
        case 0x09:
            return "MIFARE Mini";
        case 0x10:
            return "MIFARE Plus";
        case 0x11:
            return "MIFARE Plus";
        case 0x18:
            return "MIFARE Classic 4K";
        case 0x20:
            return "MIFARE DESFire";
        case 0x28:
            return "MIFARE DESFire EV1";
        case 0x00:
            return "MIFARE Ultralight";
        case 0x01:
            return "MIFARE TNP3XXX";
        default:
            return "Unknown";
    }
}
