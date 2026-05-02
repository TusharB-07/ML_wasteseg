const axios = require('axios');
const FormData = require('form-data');
const fs = require('fs');
const path = require('path');

// Configuration
const SERVER_URL = 'http://localhost:3000/analyze';
const IMAGE_PATH = 'test_waste.jpg'; // Place an image file named this in the backend folder

async function simulateUpload() {
  if (!fs.existsSync(IMAGE_PATH)) {
    console.error(`Error: File "${IMAGE_PATH}" not found.`);
    console.log("Please place a JPEG image named 'test_waste.jpg' in the backend folder.");
    return;
  }

  const form = new FormData();
  form.append('image', fs.createReadStream(IMAGE_PATH));

  try {
    console.log(`Sending ${IMAGE_PATH} to ${SERVER_URL}...`);
    const response = await axios.post(SERVER_URL, form, {
      headers: {
        ...form.getHeaders(),
      },
    });

    console.log('--- Response from Server ---');
    console.log(JSON.stringify(response.data, null, 2));
    
    if (response.data.result === 'dry') {
      console.log("Action: Servo would move to DRY (180°)");
    } else if (response.data.result === 'wet') {
      console.log("Action: Servo would move to WET (0°)");
    }
  } catch (error) {
    console.error('Error during simulation:', error.message);
    if (error.response) {
      console.error('Server response:', error.response.data);
    }
  }
}

simulateUpload();
