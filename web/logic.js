const chatForm = document.getElementById('chat-form');
const messageInput = document.getElementById('message-input');
const chatMessages = document.getElementById('chat-messages');

// --- MQTT LOGIC ---
const MQTT_BROKER = 'ws://172.16.55.132:1883';
const MQTT_PARENT_INBOX_TOPIC = '/parent/inbox';
const MQTT_CHILD_INBOX_TOPIC = '/child/inbox';

const client = mqtt.connect(MQTT_BROKER);

client.on('connect', () => {
    console.log("Connected to MQTT broker");
    client.subscribe(MQTT_PARENT_INBOX_TOPIC);
});

client.on('message', (topic, message) => {
    appendMessage(message.toString(), 'received');
});

// --- CHAT LOGIC ---
function appendMessage(text, type) {
    const msgDiv = document.createElement('div');
    msgDiv.classList.add('message', type);
    msgDiv.textContent = text;
    chatMessages.appendChild(msgDiv);
    
    // Auto-scroll to bottom
    chatMessages.scrollTop = chatMessages.scrollHeight;
}

chatForm.addEventListener('submit', (e) => {
    e.preventDefault();
    const message = messageInput.value.trim();
    
    if (message) {
        // UI Update
        appendMessage(message, 'sent');
        
        // Send via MQTT
        client.publish(MQTT_CHILD_INBOX_TOPIC, message);

        messageInput.value = '';
    }
});