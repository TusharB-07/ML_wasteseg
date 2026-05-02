const express = require('express');
const multer = require('multer');
const Groq = require('groq-sdk');
const dotenv = require('dotenv');
const cors = require('cors');
const fs = require('fs');

dotenv.config();

const app = express();
const port = process.env.PORT || 3000;

app.use(cors());
app.use(express.json());

const groq = new Groq({
  apiKey: process.env.GROQ_API_KEY,
});

const upload = multer({ storage: multer.memoryStorage() });

app.post('/analyze', upload.single('image'), async (req, res) => {
  try {
    if (!req.file) {
      return res.status(400).json({ error: 'No image uploaded' });
    }

    const base64Image = req.file.buffer.toString('base64');

    const chatCompletion = await groq.chat.completions.create({
      messages: [
        {
          role: 'user',
          content: [
            {
              type: 'text',
              text: "Classify this waste as 'dry' or 'wet'. Answer ONLY one word: 'dry' or 'wet'.",
            },
            {
              type: 'image_url',
              image_url: {
                url: `data:image/jpeg;base64,${base64Image}`,
              },
            },
          ],
        },
      ],
      model: 'llama-3.2-11b-vision-preview',
    });

    const result = chatCompletion.choices[0].message.content.trim().toLowerCase();
    
    // Basic validation to ensure we only return 'dry' or 'wet'
    const finalResult = result.includes('wet') ? 'wet' : (result.includes('dry') ? 'dry' : 'unknown');

    console.log(`Classification result: ${finalResult}`);
    res.json({ result: finalResult });

  } catch (error) {
    console.error('Error analyzing image:', error);
    res.status(500).json({ error: 'Inference failed' });
  }
});

app.get('/health', (req, res) => {
  res.json({ status: 'ok' });
});

app.listen(port, () => {
  console.log(`Server running at http://localhost:${port}`);
});
