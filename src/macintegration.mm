#ifdef Q_OS_MAC

#import "macintegration.h"
#import <Cocoa/Cocoa.h>
#include <QDebug>

MacIntegration* MacIntegration::m_instance = nullptr;

MacIntegration::MacIntegration(QObject *parent)
    : QObject(parent)
{
}

MacIntegration::~MacIntegration()
{
}

MacIntegration* MacIntegration::instance()
{
    if (!m_instance) {
        m_instance = new MacIntegration();
    }
    return m_instance;
}

void MacIntegration::setupMenuBar()
{
    // Create application menu
    id menubar = [NSMenu new];
    id appMenuItem = [NSMenuItem new];
    [menubar addItem:appMenuItem];
    [NSApp setMainMenu:menubar];
    
    id appMenu = [NSMenu new];
    NSString* appName = [[NSProcessInfo processInfo] processName];
    id quitTitle = [NSString stringWithFormat:@"Quit %@", appName];
    id quitMenuItem = [[NSMenuItem alloc] initWithTitle:quitTitle
                                                 action:@selector(terminate:)
                                          keyEquivalent:@"q"];
    [appMenu addItem:quitMenuItem];
    [appMenuItem setSubmenu:appMenu];
}

void MacIntegration::setDockIcon(bool visible)
{
    NSApplication *app = [NSApplication sharedApplication];
    if (visible) {
        [app setApplicationIconImage:nil];
    } else {
        [app setApplicationIconImage:nil];
    }
}

void MacIntegration::bounceDockIcon()
{
    NSApplication *app = [NSApplication sharedApplication];
    [app requestUserAttention:NSApplicationRequestUserAttentionCritical];
}

void MacIntegration::sendNativeNotification(const QString &title, const QString &message)
{
    NSUserNotification *notification = [[NSUserNotification alloc] init];
    notification.title = title.toNSString();
    notification.informativeText = message.toNSString();
    notification.soundName = NSUserNotificationDefaultSoundName;
    
    [[NSUserNotificationCenter defaultUserNotificationCenter] 
        deliverNotification:notification];
}

bool MacIntegration::isDarkModeEnabled()
{
    NSUserDefaults *defaults = [NSUserDefaults standardUserDefaults];
    NSDictionary *dict = [defaults persistentDomainForName:NSGlobalDomain];
    id style = [dict objectForKey:@"AppleInterfaceStyle"];
    return (style && [@"Dark" isEqualToString:style]);
}

qreal MacIntegration::getBackingScaleFactor()
{
    NSWindow *window = [NSApp mainWindow];
    if (window) {
        return [window backingScaleFactor];
    }
    
    NSScreen *screen = [NSScreen mainScreen];
    return [screen backingScaleFactor];
}

#endif // Q_OS_MAC
