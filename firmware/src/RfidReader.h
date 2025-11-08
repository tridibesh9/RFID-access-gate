/**
 * RfidReader.h
 *
 * Manages MFRC522 RFID reader functionality.
 * Handles card detection, UID reading, and debouncing.
 */

#ifndef RFID_READER_H
#define RFID_READER_H

#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>
#include "config.h"

class RfidReader {
public:
    /**
     * Constructor
     */
    RfidReader();

    /**
     * Initialize RFID reader
     * @return true if initialization successful
     */
    bool begin();

    /**
     * Check if a new card is present and read it
     * Call this regularly in the main loop
     * @return true if a new card was detected
     */
    bool checkForTag();

    /**
     * Get the UID of the last scanned tag
     * @return UID as hex string (e.g., "C7 B1 1A 29")
     */
    String getTagUid();

    /**
     * Get the UID as a byte array
     * @param buffer Buffer to store UID bytes
     * @param bufferSize Size of the buffer
     * @return Number of bytes copied
     */
    uint8_t getTagUidBytes(uint8_t* buffer, uint8_t bufferSize);

    /**
     * Get the card type (PICC type)
     * @return Card type as string
     */
    String getCardType();

    /**
     * Check if reader is ready
     * @return true if reader is functioning
     */
    bool isReady();

    /**
     * Perform RFID reader self-test
     * @return true if self-test passed
     */
    bool selfTest();

    /**
     * Reset the RFID reader
     */
    void reset();

    /**
     * Halt current card communication
     */
    void halt();

    /**
     * Get firmware version of MFRC522
     * @return Firmware version as hex value
     */
    uint8_t getFirmwareVersion();

private:
    MFRC522* _mfrc522;
    String _lastUid;
    uint32_t _lastReadTime;
    uint32_t _debounceTime;
    bool _isInitialized;

    /**
     * Convert UID byte array to hex string
     * @param uid Pointer to UID bytes
     * @param size Size of UID
     * @return UID as formatted hex string
     */
    String _uidToString(byte* uid, byte size);

    /**
     * Check if enough time has passed since last read (debouncing)
     * @return true if debounce time has elapsed
     */
    bool _checkDebounce();

    /**
     * Get PICC type name
     * @param piccType PICC type byte
     * @return Type name as string
     */
    String _getPiccTypeName(byte piccType);
};

#endif // RFID_READER_H
