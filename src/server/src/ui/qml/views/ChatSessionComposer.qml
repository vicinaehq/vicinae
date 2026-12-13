pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

ChatComposer {
    id: root
    required property ChatSession session
    signal messageSent

    text: session.draft
    onTextChanged: session.draft = text
    busy: session.streaming
    attachments: session.attachments
    submissionEnabled: session.canSend
    message: session.attachmentMessage
    modelItems: session.modelSelectorItems
    currentModel: session.modelSelectorCurrentItem
    reasoningItems: session.reasoningItems
    currentReasoning: session.currentReasoning
    supportsFastMode: session.supportsFastMode
    fastMode: session.fastMode
    fastModeWarning: session.fastModeWarning
    onFastModeToggled: session.toggleFastMode()
    toolApproval: session.toolApproval
    onSubmitted: text => {
        if (session.send(text)) {
            root.text = "";
            messageSent();
        }
    }
    onCancelled: session.cancel()
    onModelActivated: item => session.selectModel(item.id)
    onReasoningActivated: item => session.selectReasoning(item.id)
    onToolApproved: always => session.approveTool(always)
    onToolDeclined: session.declineTool()
}
