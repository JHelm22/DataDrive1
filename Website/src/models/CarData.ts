import mongoose from 'mongoose';

const CarDataSchema = new mongoose.Schema({
  timestamp: {
    type: Date,
    required: true,
    default: Date.now,
  },
  speed: {
    type: Number,
    required: true,
  },
  acceleration: {
    type: Number,
    required: true,
  },
  rpm: {
    type: Number,
    required: true,
  },
  temperature: {
    type: Number,
    required: true,
  },
  latitude: {
    type: Number,
    required: true,
  },
  longitude: {
    type: Number,
    required: true,
  },
  runId: {
    type: String,
    required: true,
  },
});

export default mongoose.models.CarData || mongoose.model('CarData', CarDataSchema); 