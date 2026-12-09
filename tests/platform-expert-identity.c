// The platform expert device and sysctl name Darling's own platform, not real Apple hardware.
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOKitLib.h>
#include <stdio.h>
#include <string.h>
#include <sys/sysctl.h>

static int failures;

static void expect(int ok, const char *what)
{
    printf("%s %s\n", ok ? "PASS" : "FAIL", what);
    if (!ok)
        failures++;
}

// device-tree strings are NUL-terminated data
static int dataEquals(io_service_t service, CFStringRef key, const char *expected)
{
    CFTypeRef value = IORegistryEntryCreateCFProperty(service, key, kCFAllocatorDefault, 0);
    int equal = value && CFGetTypeID(value) == CFDataGetTypeID()
        && strncmp((const char *)CFDataGetBytePtr(value), expected, CFDataGetLength(value)) == 0
        && (size_t)CFDataGetLength(value) >= strlen(expected);
    if (value)
        CFRelease(value);
    return equal;
}

int main(void)
{
    char model[64] = "";
    size_t length = sizeof(model);
    expect(sysctlbyname("hw.model", model, &length, NULL, 0) == 0 && strcmp(model, "Darling1,1") == 0, "hw.model is Darling1,1");

    io_service_t service = IOServiceGetMatchingService(kIOMasterPortDefault, IOServiceMatching("IOPlatformExpertDevice"));
    expect(service != IO_OBJECT_NULL, "the platform expert device exists");
    if (service != IO_OBJECT_NULL) {
        expect(dataEquals(service, CFSTR("manufacturer"), "Darling"), "the manufacturer is Darling");
        expect(dataEquals(service, CFSTR("model"), "Darling1,1"), "the model is Darling1,1");
        CFTypeRef board = IORegistryEntryCreateCFProperty(service, CFSTR("board-id"), kCFAllocatorDefault, 0);
        expect(board == NULL, "there is no board ID");
        if (board)
            CFRelease(board);
        IOObjectRelease(service);
    }

    printf(failures ? "FAIL (%d)\n" : "PASS\n", failures);
    return failures != 0;
}
